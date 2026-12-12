#include"queue.h"
#include<stdlib.h>

Queue::Queue() {
	front = rear = 0;
	front_ptr = rear_ptr = NULL;
}

int Queue::push(long int i) {
	if (!(rear % PAGE_FRAME_SIZE)) {
		long int *new_page_frame = (long int *) malloc(sizeof(long int) * PAGE_FRAME_SIZE);
		Node *new_page_table = new Node;

		if (!new_page_frame || !new_page_table) return 1;

		new_page_table->next = NULL;
		new_page_table->page_frame = new_page_frame;
		new_page_frame[0] = i;

		if (isEmpty())
			front_ptr = rear_ptr = new_page_table;
		else
			rear_ptr = (rear_ptr->next = new_page_table);
	} else
		rear_ptr->page_frame[rear % PAGE_FRAME_SIZE] = i;

	rear++;
	return 0;
}

int Queue::pop(long int &i) {
	if (isEmpty()) return 1;

	if (!(front % PAGE_FRAME_SIZE) && front) {
		Node *temp = front_ptr;
		front_ptr = front_ptr->next;
		free(temp->page_frame);
		delete temp;
	}

	i = front_ptr->page_frame[front % PAGE_FRAME_SIZE];

	front++;

	return 0;
}

