#include "Delete.h"

Delete::Delete(ArrayList* list) {
	listInstance = list;
}
// Do we want to allow delete through indexing or through specific reference?
// delete 1 | delete 4-6
// delete gay and cringe
void Delete::execute() {
	listInstance->deleteElement()
}

//
void Delete::help() {

}

Delete::~Delete() {

}