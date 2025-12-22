#include "Range.h"

Range::Range() {
	clearRange();
}

Range::Range(int start, int end) {
	setRange(start, end);
}

int Range::getStart() {
	return range.start;
}

int Range::getEnd() {
	return range.end;
}

void Range::setRange(int start, int end) {
	setStart(start);
	setEnd(end);
}
void Range::setStart(int start) {
	range.start = start;
}
void Range::setEnd(int end) {
	range.end = end;
}

void Range::clearRange() {
	range = { 0,0 };
}

Range::~Range() {

}