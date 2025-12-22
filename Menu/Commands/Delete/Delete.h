#ifndef Delete_H
#define Delete_H

#include "Command.h"
#include "ArrayList.h"

#include <string>
#include "Range.h"

class Delete : public Command {
	private:
		TrieNode* inputTree;
		std::string errorMessage;

		void deleteElement(int index);
		bool validDeletionRange(Range* deletionRange);
		Range* setDeletionRange(int first, int last);
		int getIndexValue(Range range, std::string* indexString);
		Range* getRange(std::string* indexString, int hyphenPos);
		void deleteByRange(std::string* range, int hyphenPos);
		void deleteByIndex(std::string* indexString);
		int getHyphen(std::string* indexString);
		void deleteByWord(std::string* word);
		
	public:
		Delete(ArrayList* list);
		void execute() override;
		void help() override;
		~Delete();
};

#endif