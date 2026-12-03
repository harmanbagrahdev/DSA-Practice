// FIFO
#include <bits/stdc++.h>
using namespace std;

class QueueArr {
  public:
    int q[50];
    int front = -1, rear = -1, arrSize = 0;

    void push(int el) {
      if(isFull()) {
        cout << "Queue is full\n";
        return;
      }
      if(isEmpty()) {
        front = rear = 0;
      }
      else q[(rear + 1) % 50] = el;

      arrSize++;
    }

    int peek() {
      if(isEmpty()) {
        cout << "Queue is empty\n";
        return -1;
      }
      return q[front];
    }

    int pop() {
      if(isEmpty()) {
        cout << "Queue is empty\n";
        return -1;
      }

      int x = q[front];
      
      if(arrSize == 1) {
        front = rear = -1;
      }
      
      int front = (front + 1) % 50;
      arrSize--;

      return x;
    }

    bool isEmpty() {
      return arrSize == 0;
    }

    bool isFull() {
      return arrSize == 50;
    }
};

int main() {
  QueueArr s;
  cout << s.isEmpty() << endl;
  s.push(1);
  cout << s.peek() << endl;
  s.push(2);
  s.push(3);
  s.push(4);
  s.push(5);
  cout << s.pop() << endl;
  cout << s.peek() << endl;
  s.push(6);
  s.push(7);
  cout << s.isFull() << endl;
}


// Implmentation using LL
struct Node {
  int data;
  Node* next;
  Node(int val) : data(val), next(nullptr) {}
};

class QueueLL {
  public:
    Node* front = nullptr;
    Node* rear = nullptr;
    int size = 0;

  void push(int el) {
    Node* newNode = new Node(el);
    if (isEmpty()) {
      front = rear = newNode;
    } else {
      rear->next = newNode; // Link old rear to new node
      rear = newNode;       // Update rear pointer
    }
    size++;
  }

  int pop() {
    if (isEmpty()) {
      cout << "Queue is empty\n";
      return -1;
    }
    Node* temp = front;
    int poppedVal = temp->data;
    front = front->next;      // Advance front

    if (front == nullptr) {   // If queue became empty, reset rear too
      rear = nullptr;
    }

    delete temp;              // Free memory
    size--;
    return poppedVal;
  }

  int peek() {
    if (isEmpty()) {
      cout << "Queue is empty\n";
      return -1;
    }
    return front->data;
  }

  bool isEmpty() {
    return front == nullptr;
  }
};

int main() {
  QueueLL q;
  cout << "Empty: " << q.isEmpty() << "\n"; // 1
  q.push(10);
  q.push(20);
  q.push(30);
  cout << "Peek: " << q.peek() << "\n";     // 10
  cout << "Pop: " << q.pop() << "\n";       // 10
  cout << "Peek: " << q.peek() << "\n";     // 20
  return 0;
}