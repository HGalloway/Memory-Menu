#ifndef SHOW_H
#define SHOW_H

#include "Command.h"

class Show : public Command {
	private:
		void updateLineSize(int* lineSize);
	public:
		Show(ArrayList* list);
		void execute() override;
		void help() override;
		~Show();
};
#endif