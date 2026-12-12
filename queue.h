#ifndef IMAGIFIER_QUEUE
#define IMAGIFIER_QUEUE
#define PAGE_FRAME_SIZE 256

typedef struct Node {
	long int *page_frame;
	Node *next;
} Node;

class Queue {
	Node *page_table;
	long int front, rear;
	Node *front_ptr, *rear_ptr;

	public:
	Queue();
	int push(long int);
	int pop(long int &);

	inline int isEmpty() {
		return front == rear;
	}
};

#endif
