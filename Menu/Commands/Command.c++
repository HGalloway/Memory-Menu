#include "Command.h"

Command::Command() {
	ioInstance = MenuIO::getInstance(0);
}

Command::~Command() = default;