#ifndef STACK_H
#define STACK_H
#include <iostream>
#include <string>

using std::ostream;
using std::string;
using std::to_string;

template <class Type>
struct Node
{
  Type data;
  Node<Type>* next{nullptr};
};

template <class Type>
class Stack;

template <class Type>
ostream& operator<<(ostream&, const Stack<Type>& stack);

template <class Type>
class Stack
{
friend ostream& operator<< <>(ostream&, const Stack<Type>& list);
public:
  Stack();
  Stack(const Stack& other);
  Stack<Type>& operator=(const Stack<Type>& other);
  ~Stack();

  int size() const;
  bool empty() const;
  Type top() const;
  void push(const Type&);
  void pop();
  void pop(int);
  Type topPop();
  void clear();
private:
  Node<Type>* head { nullptr };
  Node<Type>* tail { nullptr };
  int listSize = 0;

  void printStack(ostream& out, const Node<Type>* node) const;
};

template <class Type>
Stack<Type>::Stack()
{
}

template <class Type>
Stack<Type>::Stack(const Stack<Type>& other)
{
  *this = other;
}

template <class Type>
Stack<Type>& Stack<Type>::operator=(const Stack& other)
{
  clear();
  Node<Type>* curNode = other.head;
  while (curNode != nullptr) {
    Node<Type>* newNode = new Node<Type>;
    newNode -> data = curNode -> data;
    newNode -> next = nullptr;

    if (tail == nullptr) {
      head = newNode;
    }
    else {
      tail -> next = newNode;
    }
    tail = newNode;
    listSize++;
    curNode = curNode -> next;
  }

  return *this;
}

template <class Type>
Stack<Type>::~Stack()
{
  clear();
}

template <class Type>
int Stack<Type>::size() const
{
  return listSize;
}

template <class Type>
bool Stack<Type>::empty() const
{
  return listSize == 0;
}

template <class Type>
Type Stack<Type>::top() const
{
  if (head == nullptr) {
    throw std::logic_error ("Stack is empty");
  }
  else {
    return head -> data;
  }
}

template <class Type>
void Stack<Type>::push(const Type& item)
{
  Node<Type>* newNode = new Node<Type>{item, head};
  head = newNode;
  listSize++;
  if (tail == nullptr) {
    tail = newNode;
  }
}

template <class Type>
void Stack<Type>::pop()
{
  if (head == nullptr) {
    return;
  } 
  if (head == tail) {
    delete head;
    head = nullptr;
    tail = nullptr;
  }
  else {
    Node<Type>* popNode = head;
    head = head -> next;
    delete popNode;
  }
  listSize--;
}

template <class Type>
void Stack<Type>::pop(int count)
{
  int i = 0;
  while (i < count && head != nullptr) {
    pop();
    i++;
  }
}

template <class Type>
Type Stack<Type>::topPop()
{
  Type ret = top();
  pop();
  return ret;
}

template <class Type>
void Stack<Type>::clear()
{
  Node<Type>* curNode = head;
  while (curNode != nullptr) {
    Node<Type>* toDelete = curNode;
    curNode = curNode -> next;
    delete toDelete;
  }
  head = nullptr;
  tail = nullptr;
  listSize = 0;
}

template <class Type>
void Stack<Type>::printStack(ostream& out, const Node<Type>* node) const
{
  if (node == nullptr) {
    return;
  }
  printStack(out, node -> next);
  if (node -> next != nullptr) {
    out << "->";
  }
  out << node -> data;

}

template <class Type>
ostream& operator<<(ostream& out, const Stack<Type>& list)
{
  list.printStack(out, list.head);
  return out;
}
#endif // STACK_H
