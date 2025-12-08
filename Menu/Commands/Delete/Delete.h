#ifndef Delete_H
#define Delete_H

#include "Command.h"
#include "ArrayList.h"

#include <string>
#include "Range.h"

class Delete : public Command {
	private:
		TrieNode* inputTree;

		/*int matchString();
		void deleteByElement();*/
		void deleteElement(int index);
		void setRange(Range* range);
		int getFirst(int hyphenIndex, char currentChar);
		int getLast(int lastIndex, char currentChar);
		Range getRange(std::string* currentString);
		void deleteByRange();
		void deleteByIndex(int index);
		void deleteByWord(std::string* word);
		bool deleteByIndexOrElement();
		
	public:
		Delete(ArrayList* list);
		void execute() override;
		void help() override;
		~Delete();
};

#endif