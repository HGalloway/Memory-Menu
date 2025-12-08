#ifndef Add_H
#define Add_H

#include "Command.h"
#include "TrieNode.h"

#include <string>

class Add : public Command {
	private:
		TrieNode* inputTree;
		bool pullLast;
		std::string lastString;
		void add(std::string word);
		void checkLast(std::string word);
	public:
		Add(ArrayList* list);
		void execute() override;
		void help() override;
		~Add();
};
#endif