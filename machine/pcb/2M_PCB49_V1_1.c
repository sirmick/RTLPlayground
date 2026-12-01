#define MACHINE_CHIPSET RTL8372
/* An RTL8238B PoE controller, its firmware in the machine data region
 * (layout.h MDATA_*): the web UI offers a PoE firmware upload (/mdata). */
#define MACHINE_POE 1
#include "machine_defs.h"

/*
 * MokerLink POE-2G040210GSM, PCB 2M-PCB49-V1.1: 4 x 2.5G PoE + 2 x 10G SFP+,
 * RTL8372. Started from the non-PoE 2G040210GSM (2M-PCB43-V1.1,
 * KP_9000_6XHML_X2_V1_1); every pin below was checked on this board.
 * See doc/devices/2M-PCB49-V1.1.md.
 *
 * PoE: 2M_PCB49_V1_1_init.c loads the RTL8238B's image at boot when the
 * firmware image carries one (tools/add_pse_image.py). Without it the switch
 * works normally and PoE stays off.
 */
__code const struct machine machine = {
	MACHINE_COMMON_SETTING,
	// The stock firmware keeps the switch's MAC address here
	.mac_flash_offset = 0x1FC000,
	// Front ports 1-4 copper (logical 4-7), 5 the left cage (logical 8, SerDes
	// 1), 6 the right one (logical 3, SerDes 0, as on the SWTG024AS boards: a
	// DAC in the right cage links on MAC 3)
	.log_to_phys_port = {NOP, NOP, NOP, 6, 1, 2, 3, 4, 5},
	// SFP pins, seen on this board by moving a module between the cages: module
	// detect is low while a module is in, and the EEPROM answers on the bus
	// listed. No GPIO input changed for LOS, so it isn't used.
	.sds_settings[1].usage = SDS_SFP,
	.sds_settings[1].sds_settings_t.sfp.pin_detect = GPIO38,
	.sds_settings[1].sds_settings_t.sfp.pin_los = GPIO_NA,
	.sds_settings[1].sds_settings_t.sfp.pin_tx_disable = GPIO_NA,
	.sds_settings[1].sds_settings_t.sfp.i2c = I2CBUS( GPIO39_I2C_SDA4, GPIO40_I2C_SCL3_MDC1 ),
	.sds_settings[0].usage = SDS_SFP,
	.sds_settings[0].sds_settings_t.sfp.pin_detect = GPIO37,
	.sds_settings[0].sds_settings_t.sfp.pin_los = GPIO_NA,
	.sds_settings[0].sds_settings_t.sfp.pin_tx_disable = GPIO_NA,
	.sds_settings[0].sds_settings_t.sfp.i2c = I2CBUS( GPIO41_I2C_SDA3_MDIO1, GPIO40_I2C_SCL3_MDC1 ),
	// Reset button: GPIO48, low while pressed (seen on this board)
	.reset_pin = GPIO48_I2C_SCL1,
	// LED 28 lights the front's "S" LED, steadily: the system LED states
	// (blinking, off) had no effect on it in a live test
	.high_leds = { .mux = LED_27 | LED_28_SYS | LED_29, .enable = LED_28_SYS | LED_29 },
	// RJ45 ports use set 0, the SFP ports set 1
	.port_led_set = { 0, 0, 0, 1, 0, 0, 0, 0, 1},
	.led_sets = {
		{   /* RJ45: LED 0 amber, LED 1 green */
			LEDS_1G | LEDS_100M | LEDS_10M | LEDS_LINK | LEDS_ACT,
			LEDS_2G5 | LEDS_10G | LEDS_LINK | LEDS_ACT,
			0,
			0,
		}, { /* SFP: single green LED */
			LEDS_2G5 | LEDS_1G | LEDS_100M | LEDS_10M | LEDS_LINK | LEDS_ACT | LEDS_10G,
			0,
			0,
			0,
		}},
	// LED pads, found by lighting them in turn: 9/10 port 1 amber/green, 12/15 port 2,
	// 18/21 port 3, 24/25 port 4, 26 port 5 (left SFP, MAC 8), 6 port 6 (right SFP, MAC 3; enabled
	// in 2M_PCB49_V1_1_init.c)
	.led_mux_custom = 1,
	.led_mux = { 0x3f, 0x3f, 0x3f, 0x3f, 0x3f, // 65e0
		     0x3f, 0x0c, 0x3f, 0x3f, 0x10, // 65e4
		     0x11, 0x3f, 0x14, 0x3f, 0x3f, // 65e8
		     0x15, 0x3f, 0x3f, 0x18, 0x3f, // 65ec
		     0x3f, 0x19, 0x3f, 0x3f, 0x1c, // 65f0
		     0x1d, 0x20, 0x3f },
};
