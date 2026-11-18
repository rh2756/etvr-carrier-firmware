#include "tusb.h"

// cppcheck-suppress unusedFunction ; This is a TinyUSB Callback.
void tud_cdc_rx_cb(uint8_t itf)
{
	(void)itf;
	tud_cdc_read_flush();
}