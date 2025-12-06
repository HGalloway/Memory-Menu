 #ifndef QUEUE_H
#define QUEUE_H

#include <stdexcept>
#include <string>

class Queue {
    private:
        int maxSize, front = 0;
        int currentCount = 0;
        std::string* queueArray;
        std::string poppedString;

        std::string* newArray(int size);
        void resize(int newSize);

        void resetCounts();
    public:
        Queue(int numOfStrings);

        void push(std::string value);
        std::string* pop(); 
        std::string* get();
        std::string* get(int index);
        
        int getSize();
        int getCount();
        void extend(int numSpaces);
        void clear();
        bool isFull();
        bool isEmpty();
        ~Queue();
};

#endif