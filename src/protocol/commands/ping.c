#include "protocol/protocol.h"
#include <string.h>

#define MINIMUM_REQUIRED_PROTOCOL_VERSION = 1

static const char *const PONG = "Pong!";

void command_handler_return_ping()
{
	send_command(PING, PONG, strlen(PONG));
}