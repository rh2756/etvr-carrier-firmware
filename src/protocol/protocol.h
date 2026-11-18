#ifndef PROTOCOL_H
#define PROTOCOL_H

#include "tusb_config.h"
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

#define PROTOCOL_CDC_INTERFACE 0
#define PROTOCOL_VERSION 1
#define PROTOCOL_DELIMITER 0xD5
#define PROTOCOL_MAX_FRAME_SIZE CFG_TUD_CDC_TX_BUFSIZE
#define PROTOCOL_TIMEOUT_MS 1000

	typedef enum
	{
		UNKNOWN = 0,
		ACK,
		PING,
	} protocol_command_t;

	/**
	 * @brief Writes data to the CDC serial port.
	 * @param buffer Data to write.
	 * @param buffer_length Number of bytes to write from the buffer.
	 * @returns True if the write was successful, False if the timeout was reached.
	 */
	bool serial_write(const uint8_t itf, const void *buffer, uint32_t buffer_length);

	/**
	 * @brief Sends a command over the CDC serial port.
	 * @param command Command to send.
	 * @param payload Optional payload data.
	 * @param payload_length Length of the payload. If there is no payload, set the length to 0.
	 * @returns If the command was sent successfully.
	 */
	bool send_command(const protocol_command_t command, const void *payload, const uint16_t payload_length);

	/* Command handlers */
	void command_handler_return_ping();

#ifdef __cplusplus
} /* Extern C */
#endif

#endif /* PROTOCOL_H */