-- =============================================================================
--  tb_axi_musica: testbench del IP axi_musica. Grupo 9 · IEE2463 SEP · Proyecto 2.
--
--  Simula al procesador escribiendo y leyendo registros por AXI4-Lite y mide la
--  salida BUZZER_PWM ciclo a ciclo. Pruebas:
--    1. Leer ID (0x0C) -> 0x50320009.
--    2. PERIODO = 100, VOLUMEN = 0, EN = 1 -> periodo 100 ciclos, 50 en alto.
--    3. VOLUMEN = 3                        -> 6 ciclos en alto (100 >> 4).
--    4. vio_mute = 1                       -> sin pulsos y nota_actual = 0.
--    5. EN = 0                             -> sin pulsos.
--  Se usa un periodo de 100 ciclos (1 MHz) en vez de una nota real (~200 000
--  ciclos) para que la simulacion sea corta; la logica es la misma.
--
--  Correr: scripts/sim_axi_musica.bat (o en Vivado: Add Sources > simulation).
-- =============================================================================
library ieee;
use ieee.std_logic_1164.all;
use ieee.numeric_std.all;

entity tb_axi_musica is
end tb_axi_musica;

architecture sim of tb_axi_musica is
	constant T_CLK : time := 10 ns;   -- 100 MHz, igual que el reloj AXI del PS

	signal clk, resetn : std_logic := '0';
	signal awaddr, araddr : std_logic_vector(3 downto 0) := (others => '0');
	signal awvalid, wvalid, bready, arvalid, rready : std_logic := '0';
	signal awready, wready, bvalid, arready, rvalid : std_logic;
	signal wdata, rdata : std_logic_vector(31 downto 0) := (others => '0');
	signal bresp, rresp : std_logic_vector(1 downto 0);
	signal pwm, mute : std_logic := '0';
	signal nota : std_logic_vector(19 downto 0);
	signal fin : boolean := false;
begin
	clk <= not clk after T_CLK / 2 when not fin;

	dut : entity work.axi_musica_v1_0
		port map (
			BUZZER_PWM => pwm, vio_mute => mute, nota_actual => nota,
			s00_axi_aclk => clk, s00_axi_aresetn => resetn,
			s00_axi_awaddr => awaddr, s00_axi_awprot => "000", s00_axi_awvalid => awvalid,
			s00_axi_awready => awready, s00_axi_wdata => wdata, s00_axi_wstrb => "1111",
			s00_axi_wvalid => wvalid, s00_axi_wready => wready, s00_axi_bresp => bresp,
			s00_axi_bvalid => bvalid, s00_axi_bready => bready,
			s00_axi_araddr => araddr, s00_axi_arprot => "000", s00_axi_arvalid => arvalid,
			s00_axi_arready => arready, s00_axi_rdata => rdata, s00_axi_rresp => rresp,
			s00_axi_rvalid => rvalid, s00_axi_rready => rready);

	estimulo : process
		-- Escritura AXI4-Lite: lo mismo que hace Xil_Out32(base + dir, dato) en C
		procedure axi_escribir(dir : integer; dato : integer) is
		begin
			awaddr <= std_logic_vector(to_unsigned(dir, 4));
			wdata  <= std_logic_vector(to_unsigned(dato, 32));
			awvalid <= '1'; wvalid <= '1'; bready <= '1';
			loop wait until rising_edge(clk); exit when awready = '1' and wready = '1'; end loop;
			awvalid <= '0'; wvalid <= '0';
			loop wait until rising_edge(clk); exit when bvalid = '1'; end loop;
			bready <= '0';
		end procedure;

		-- Lectura AXI4-Lite: lo mismo que Xil_In32(base + dir)
		procedure axi_leer(dir : integer; variable dato : out std_logic_vector(31 downto 0)) is
		begin
			araddr <= std_logic_vector(to_unsigned(dir, 4));
			arvalid <= '1'; rready <= '1';
			loop wait until rising_edge(clk); exit when arready = '1'; end loop;
			arvalid <= '0';
			loop wait until rising_edge(clk); exit when rvalid = '1'; end loop;
			dato := rdata;
			rready <= '0';
		end procedure;

		-- Mide un pulso completo del PWM: ciclos en '1' y ciclos de periodo
		procedure medir_pwm(variable alto, total : out integer) is
			variable a, t : integer := 0;
		begin
			-- En cada flanco de clk el proceso ve el valor de pwm del ciclo anterior,
			-- por eso se sale del lazo antes de sumar.
			wait until rising_edge(pwm);
			loop wait until rising_edge(clk); exit when pwm = '0'; a := a + 1; end loop;
			t := a + 1;   -- + el primer ciclo en '0' recien visto
			loop wait until rising_edge(clk); exit when pwm = '1'; t := t + 1; end loop;
			alto := a; total := t;
		end procedure;

		-- Revisa que no haya ningun pulso durante n ciclos
		procedure revisar_silencio(n : integer; nombre : string) is
		begin
			for i in 1 to n loop
				wait until rising_edge(clk);
				assert pwm = '0' report "FALLA " & nombre & ": hubo pulso" severity error;
			end loop;
			report "OK   " & nombre & ": sin pulsos en " & integer'image(n) & " ciclos";
		end procedure;

		variable dato : std_logic_vector(31 downto 0);
		variable alto, total : integer;
	begin
		resetn <= '0';
		wait for 5 * T_CLK;
		wait until rising_edge(clk);
		resetn <= '1';

		-- 1. ID
		axi_leer(16#0C#, dato);
		assert dato = x"50320009" report "FALLA ID: se leyo otro valor" severity error;
		report "OK   ID = 0x50320009";

		-- 2. Nota de 100 ciclos, volumen maximo
		axi_escribir(16#04#, 100);
		axi_escribir(16#08#, 0);
		axi_escribir(16#00#, 1);
		medir_pwm(alto, total);
		assert total = 100 and alto = 50
			report "FALLA vol 0: alto=" & integer'image(alto) & " total=" & integer'image(total) severity error;
		report "OK   vol 0: " & integer'image(alto) & " de " & integer'image(total) & " ciclos en alto (50 %)";
		assert to_integer(unsigned(nota)) = 100 report "FALLA nota_actual" severity error;

		-- 3. Volumen minimo
		axi_escribir(16#08#, 3);
		medir_pwm(alto, total);   -- el primer pulso puede venir a medias tras el cambio
		medir_pwm(alto, total);
		assert total = 100 and alto = 6
			report "FALLA vol 3: alto=" & integer'image(alto) & " total=" & integer'image(total) severity error;
		report "OK   vol 3: " & integer'image(alto) & " de " & integer'image(total) & " ciclos en alto (6,25 %)";

		-- 4. Silencio forzado por el VIO
		mute <= '1';
		wait until rising_edge(clk);
		revisar_silencio(300, "vio_mute");
		assert unsigned(nota) = 0 report "FALLA nota_actual con mute" severity error;
		mute <= '0';

		-- 5. EN = 0
		axi_escribir(16#00#, 0);
		wait until rising_edge(clk);
		revisar_silencio(300, "EN = 0");

		report "FIN de la simulacion";
		fin <= true;
		wait;
	end process;
end sim;
