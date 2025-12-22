#include "Command.h"

Command::Command() {
	ioInstance = MenuIO::getInstance();
}

Command::~Command() = default;