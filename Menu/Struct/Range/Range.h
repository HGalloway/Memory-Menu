#ifndef RANGE_H
#define RANGE_H

class Range {
	private:
		struct range {
			int start, end;
		};
		range range;

	public:
		Range();
		Range(int start, int end);

		int getStart();
		int getEnd();

		void setRange(int start, int end);
		void setStart(int start);
		void setEnd(int end);

		void clearRange();

		~Range();
};

#endif