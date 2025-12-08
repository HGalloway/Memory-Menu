#ifndef Add_H
#define Add_H

#include "Command.h"

class Add : public Command {
	private:
		bool pullLast;
		std::string lastString;
	public:
		Add(ArrayList* list);
		void execute() override;
		void help() override;
		~Add();
};
#endif