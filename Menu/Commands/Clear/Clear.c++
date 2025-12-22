#include "Clear.h"

Clear::Clear(ArrayList* list) {
	inputTree = ioInstance->getInputTree();
	listInstance = list;
}

int Clear::getNumberOfChoices(std::string* choices) {
	return sizeof(*choices) / sizeof(*(choices + 0));
}

int Clear::getChoiceInput(int hover, std::string* choices) {
	int key_code, numOfChoices = getNumberOfChoices(choices);
	while (true) {
		key_code = _getch();

		if (key_code == 0 || key_code == 224) {
			key_code = _getch();
			switch (key_code) {
				case 75:
					if (hover > 0) {
						hover = hover - 1;
					}
					break;
				case 77:
					if (hover < numOfChoices) {
						hover = hover + 1;
					}
					break;
			}
			outputChoices(hover, choices);
		}
		else if (key_code == '\r') {
			ioInstance->newLine();
			return hover;
		}
	}
}

void Clear::outputChoices(int hover, std::string* choices) {
	int numOfChoices = choices->size();
	std::string output;
	for (int i = 0; i < numOfChoices - 1; i++) {
		if (hover == i) {
			output = output + "\033[7m" + *(choices + i) + "\033[0m" + " ";
			continue;
		}
		output = output + *(choices + i) + " ";
	}
	ioInstance->printUpdate(output);
	output.clear();
}

bool Clear::checkWithUser() {
	int userChoice = -1, hover = 1;
	std::string choices[2] = { "yes", "no" };
	ioInstance->promptQuestion("Clear the array?");
	outputChoices(hover, choices);
	return !getChoiceInput(hover, choices);
}

void Clear::clearData() { //TODO: Maybe just use deleteRange function in delete 
	if (checkWithUser() == true) {
		std::string currentValue;
		int size = listInstance->getArraySize();
		for (int i = 0; i <= size - 1; i++) {
			currentValue = listInstance->getElement(i);
			if (currentValue != "") {
				inputTree->deleteKey(inputTree, currentValue); // Not able to add after clear
				listInstance->deleteElement(i); 
				// Update user throughout with progress bar size/10 
			}
		}
	}
}


ClearOptions Clear::hashOption(std::string option) {
	if (option == "-d") return ClearOptions::DATA;
	if (option == "-s") return ClearOptions::SCREEN;
	return ClearOptions::UNKNOWN;
}

void Clear::execute() {
	int count = ioInstance->getCount();
	if (count > 0) {
		std::string popped;
		for (int i = 0; i <= ioInstance->getCount(); i++) {
			popped = *(ioInstance->pop());
			switch (hashOption(popped)) {
				case ClearOptions::SCREEN:
					ioInstance->clearScreen();
					break;
				case ClearOptions::DATA:
					clearData();
					break;
				case ClearOptions::UNKNOWN:
					ioInstance->promptError(popped + " is not a valid Clear option!");
			}
		}
	}
	else {
		ioInstance->clearScreen();
	}
}

void Clear::help() {

}

Clear::~Clear() {

}