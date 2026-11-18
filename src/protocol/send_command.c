#include "protocol/protocol.h"
#include "tusb.h"

bool serial_write(const uint8_t itf, const void *buffer, uint32_t buffer_length)
{
	// Check interface exists.
	if (itf >= CFG_TUD_CDC)
		return false;

	if (buffer_length > 0 && buffer == NULL)
		return false;

	uint32_t bytes_written = 0;
	uint32_t last_write_time = tusb_time_millis_api();

	while (bytes_written < buffer_length)
	{
		if (!tud_cdc_n_ready(itf))
			return false;

		// Check if the timeout has been reached.
		if ((tusb_time_millis_api() - last_write_time) > PROTOCOL_TIMEOUT_MS)
			return false;

		uint32_t available_space = tud_cdc_n_write_available(itf);

		if (available_space)
		{
			uint32_t bytes_left_to_write = buffer_length - bytes_written;

			uint32_t num_bytes_written = tud_cdc_n_write(itf, (const uint8_t *)buffer + bytes_written,
														 tu_min32(bytes_left_to_write, available_space));

			// Check bytes were actually written.
			if (num_bytes_written)
			{
				bytes_written += num_bytes_written;
				last_write_time = tusb_time_millis_api();
			}
		}

		tud_cdc_n_write_flush(itf);
		tud_task();
	}

	return true;
}

bool send_command(const protocol_command_t command, const void *payload, const uint16_t payload_length)
{
	// Check payload isnt NULL with a payload length specified.
	if (payload_length > 0 && payload == NULL)
		return false;

	uint8_t header_buffer[5];
	header_buffer[0] = PROTOCOL_DELIMITER;
	header_buffer[1] = PROTOCOL_VERSION;
	header_buffer[2] = command;
	header_buffer[3] = (payload_length >> 8) & 0xFF; // First byte of 16bit length.
	header_buffer[4] = payload_length & 0xFF;		 // Second byte of 16bit length.

	bool header_write_success = serial_write(PROTOCOL_CDC_INTERFACE, header_buffer, sizeof(header_buffer));

	if (!header_write_success)
		return false;

	// Send payload if there is one.
	if (payload_length > 0)
	{
		bool payload_write_success = serial_write(PROTOCOL_CDC_INTERFACE, payload, payload_length);

		if (!payload_write_success)
			return false;
	}

	return true;
}