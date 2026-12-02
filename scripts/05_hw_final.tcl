# =============================================================================
#  05_hw_final.tcl  --  Proyecto 2 IEE2463 (SEP), grupo 9
# -----------------------------------------------------------------------------
#  Hardware de la entrega final, sobre el del avance:
#    - saca BUZZER_0 (sin AXI) y sus puertos clk, BTN0, BTN1, BTN_JY, LEDS
#    - pone axi_musica_0 (IP propio, AO3/AC6) -> BUZZER_PWM (T14)
#    - VIO: vio_mute -> IP, nota_actual -> VIO (AC5)
#    - System ILA mirando el bus S00_AXI de axi_musica_0 (AC5)
#
#  Correr con el proyecto cerrado:
#    vivado -mode batch -source scripts/05_hw_final.tcl
#  y despues scripts/03_build.tcl (bitstream + hw/P2_SEP.xsa).
# =============================================================================

set ROOT [file normalize [file join [file dirname [info script]] ..]]
if {[catch {current_project}]} {
    open_project [file join $ROOT vivado P2_SEP.xpr]
}
update_ip_catalog -rebuild
open_bd_design [get_files DEMO.bd]

if {[llength [get_bd_cells -quiet axi_musica_0]] > 0} {
    puts "INFO: axi_musica_0 ya esta; no se hace nada."
    return
}

# --- sacar BUZZER_0 y sus puertos -----------------------------------------------
delete_bd_objs [get_bd_nets -of_objects [get_bd_cells BUZZER_0]]
delete_bd_objs [get_bd_cells BUZZER_0]
delete_bd_objs [get_bd_ports {clk BTN0 BTN1 BTN_JY LEDS}]
# BUZZER.vhd ya no lo usa nadie
if {[llength [get_files -quiet BUZZER.vhd]] > 0} { remove_files [get_files BUZZER.vhd] }

# --- IP de musica -----------------------------------------------------------------
create_bd_cell -type ip -vlnv xilinx.com:user:axi_musica:1.0 axi_musica_0
apply_bd_automation -rule xilinx.com:bd_rule:axi4 -config [list \
    Clk_master {Auto} Clk_slave {Auto} Clk_xbar {Auto} \
    Master {/processing_system7_0/M_AXI_GP0} Slave {/axi_musica_0/S00_AXI} \
    ddr_seg {Auto} intc_ip {/ps7_0_axi_periph} master_apm {0} \
] [get_bd_intf_pins axi_musica_0/S00_AXI]
connect_bd_net [get_bd_pins axi_musica_0/BUZZER_PWM] [get_bd_ports BUZZER_PWM]

# --- VIO ----------------------------------------------------------------------------
create_bd_cell -type ip -vlnv xilinx.com:ip:vio:3.0 vio_0
set_property -dict [list \
    CONFIG.C_NUM_PROBE_IN {1} CONFIG.C_PROBE_IN0_WIDTH {20} \
    CONFIG.C_NUM_PROBE_OUT {1} CONFIG.C_PROBE_OUT0_WIDTH {1} \
] [get_bd_cells vio_0]
connect_bd_net [get_bd_pins processing_system7_0/FCLK_CLK0] [get_bd_pins vio_0/clk]
connect_bd_net [get_bd_pins vio_0/probe_out0] [get_bd_pins axi_musica_0/vio_mute]
connect_bd_net [get_bd_pins axi_musica_0/nota_actual] [get_bd_pins vio_0/probe_in0]

# --- System ILA sobre el bus del IP -------------------------------------------------
create_bd_cell -type ip -vlnv xilinx.com:ip:system_ila:1.1 system_ila_0
set_property -dict [list CONFIG.C_NUM_MONITOR_SLOTS {1} CONFIG.C_DATA_DEPTH {1024}] \
    [get_bd_cells system_ila_0]
connect_bd_intf_net [get_bd_intf_pins system_ila_0/SLOT_0_AXI] [get_bd_intf_pins axi_musica_0/S00_AXI]
connect_bd_net [get_bd_pins processing_system7_0/FCLK_CLK0] [get_bd_pins system_ila_0/clk]
connect_bd_net [get_bd_pins rst_ps7_0_50M/peripheral_aresetn] [get_bd_pins system_ila_0/resetn]

# --- cerrar ---------------------------------------------------------------------------
assign_bd_address
regenerate_bd_layout
validate_bd_design
save_bd_design
make_wrapper -files [get_files DEMO.bd] -top -force
update_compile_order -fileset sources_1
puts "INFO: hardware final listo (axi_musica + VIO + ILA, sin BUZZER_0)."
