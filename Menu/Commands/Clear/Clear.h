#ifndef Clear_H
#define Clear_H
#define ClearOptions_H
#include "Command.h"
#include "TrieNode.h"
#include <conio.h> // getChoice

enum class ClearOptions {
	SCREEN, 
	DATA,
	UNKNOWN
};

class Clear : public Command {
	private:
		TrieNode* inputTree;

		int getNumberOfChoices(std::string* choices);
		int getChoiceInput(int hover, std::string* choices);
		void outputChoices(int hover, std::string* choices);
		bool checkWithUser(); // TODO: Refactor to input file as getChoice function
		void clearData();
		ClearOptions hashOption(std::string option);
	public:
		Clear(ArrayList* list);
		void execute() override;
		void help() override;
		~Clear();
};
#endif