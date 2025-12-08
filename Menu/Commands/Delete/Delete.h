#ifndef Delete_H
#define Delete_H

#include "Command.h"
#include "ArrayList.h"

class Delete : public Command {
	private:

		int matchString();
		void deleteByElement();
		void deleteByIndex();
		bool deleteByIndexOrElement();
		
	public:
		Delete(ArrayList* list);
		void execute() override;
		void help() override;
		~Delete();
};

#endif