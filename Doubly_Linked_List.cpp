
/**
 * @author Arianna Jeet 
 * @date: 02/09/2026
 * @class: CSC 340 - Programming Methodology
 * @professor: Hugh Hui 
 * @assignment: Milestone #1
 * @due: 02/11/2026
 * @file Doubly_Linked_List.cpp
 * @brief Implementation of the DoublyLinkedList methods declared in doubly_linked_list.h
 */

#include <iostream> 
#include "doubly_linked_list.h" 
#include "dll_node.h" 
#include "milestone1.h" 

/**
 * @brief Constructor to initialize an empty doubly linked list.
 * Initializes the head and tail pointers to nullptr.
 */
DoublyLinkedList::DoublyLinkedList() : head(nullptr), tail(nullptr) {} 

/** 
 * @brief Destructor for the DoublyLinkedList.
 * Frees all dynamically allocated nodes in the list.
*/
DoublyLinkedList::~DoublyLinkedList() {
	clear();
}

/**
 * @brief Checks if the list is empty.
 * @return true if the list is empty, false otherwise.
 */
bool DoublyLinkedList::isEmpty() {
	return head == nullptr;
}

/**
 * @brief Inserts a new node at the head of the list.
 * @param key The integer value to insert.
 */
void DoublyLinkedList::insertAtHead(int key) { 
	DllNode* node = new DllNode(key); 
	if (!head) { 
		head = tail = node;  
	} else {  
		node->next = head; 
		head->prev = node; 
		head = node; 
	}
}

/**
 * @brief Inserts a new node at the tail of the list.
 * Creates a new node with the given key and places it at the end of the list.
 * @param key The integer value to insert at the tail.
 */
void DoublyLinkedList::insertAtTail(int key) { 
	DllNode* node = new DllNode(key);
	if (!tail) { 
		head = tail = node; 
	} else { 
		tail->next = node; 
		node->prev = tail; 
		tail = node; 
	}
}

/**
 * @brief Removes the first node with the specified key from the list.
 * Searches for the node and removes it from the list while updating the pointers. 
 * @param key The integer value to remove.
 */
void DoublyLinkedList::remove(int key) { 
	if (!head) return;  

	DllNode* cur = head; 
	while (cur) { 
		if (cur->key == key) break; 
		cur = cur->next;  
	}

	if (!cur) return; 

	if (cur == head) { 
		removeHeaderNode(); 
		return;
	}

	if (cur == tail) { 
		removeTailNode(); 
		return;
	}

	if (cur->prev) cur->prev->next = cur->next;
	if (cur->next) cur->next->prev = cur->prev; 
	delete cur; 
}
/**
 * @brief Removes the head node from the list.
 * Updates head and tail pointers appropriately.
 */
void DoublyLinkedList::removeHeaderNode() { 
	if (!head) return;  
	DllNode* tmp = head; 
	head = head->next; 
	if (head) head->prev = nullptr;   
	else tail = nullptr; 
	delete tmp;
}
/**
 * @brief Removes the tail node from the list.
 * Updates head and tail pointers appropriately.
 */
void DoublyLinkedList::removeTailNode() { 
	if (!tail) return; 
	DllNode* tmp = tail;
	tail = tail->prev; 
	if (tail) tail->next = nullptr; 
	else head = nullptr; 
	delete tmp; 
}
/**
 * @brief Moves a node with the specified key to the head of the list.
 * If the node exists, it is moved to the front of the list. 
 * @param key The integer value of the node to move to the head.
 */
void DoublyLinkedList::moveNodeToHead(int key) { 
	if (!head || head->key == key) return;  
	DllNode* cur = head; 
	while (cur && cur->key != key) cur = cur->next;  
	if (!cur) return; 

	if (cur->prev) cur->prev->next = cur->next;
	if (cur->next) cur->next->prev = cur->prev;
	if (cur == tail) tail = cur->prev; 

	cur->prev = nullptr;  
	cur->next = head; 
	if (head) head->prev = cur;
	head = cur; 
	if (!tail) tail = head; 
}
/**
 * @brief Moves a node with the specified key to the tail of the list.
 * If the node exists, it is moved to the end of the list.
 * @param key The integer value of the node to move to the tail.
 */
void DoublyLinkedList::moveNodeToTail(int key) { 
	if (!tail || tail->key == key) return; 
	DllNode* cur = head; 
	while (cur && cur->key != key) cur = cur->next; 
	if (!cur) return; 
 
	if (cur->prev) cur->prev->next = cur->next;
	if (cur->next) cur->next->prev = cur->prev;
	if (cur == head) head = cur->next; 

	
	cur->next = nullptr;
	cur->prev = tail; 
	if (tail) tail->next = cur; 
	tail = cur; 
	if (!head) head = tail; 
}
/**
 * @brief Deletes all the nodes in the list. 
 * Frees all dynamically allocated memory and resets head and tail pointers to nullptr.
 */
void DoublyLinkedList::clear() { 
	DllNode* cur = head; 
	while (cur) { 
		DllNode* next = cur->next; 
		delete cur; 
		cur = next; 
	}
	head = tail = nullptr;  
}
/**
 * @brief Prints the list from head to tail.
 * Displays each node key followed by "End of List".
 */
void DoublyLinkedList::printList() { 
	if (!head) { 
		logToFileAndConsole("Here are the List contents:");
		logToFileAndConsole("End of List");
		return;
	}
	logToFileAndConsole("Here are the List contents:"); 
	DllNode* cur = head; 
	while (cur) { 
		cur->printNode(); 
		cur = cur->next; 
	}
	logToFileAndConsole("End of List");
}
/**
 * @brief Prints the list from tail to head in reverse order.
 * Displays each node key followed by "End of List".
 */
void DoublyLinkedList::reversePrintList() {
	if (!tail) {
		logToFileAndConsole("Here are the List contents reversed:");
		logToFileAndConsole("End of List");
		return;
	}
	logToFileAndConsole("Here are the List contents reversed:");
	DllNode* cur = tail; 
	while (cur) { 
		cur->printNode(); 
		cur = cur->prev; 
	}
	logToFileAndConsole("End of List");
}

