#ifndef Command_H
#define Command_H

#include "MenuIO.h"
#include "ArrayList.h"

class Command {
	protected:
		ArrayList* listInstance;
		MenuIO* ioInstance;
	public:
		Command();
		virtual void execute() = 0;
		// TODO: Implement help function after command implmentation.
		virtual void help() = 0;
		virtual ~Command();
		
};
#endif
