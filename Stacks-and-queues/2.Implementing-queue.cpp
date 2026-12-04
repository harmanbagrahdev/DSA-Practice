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


// Implementing Queue using stack

// Approach - 1 : push takes too much time for high number of push operations!
class MyQueueA1 {
  public:
    stack<int> st1,st2;

    MyQueueA1() {
      // No neeeed
    }
    
    // T = O(2 * n)
    // S = O(2 * dynamic size)
    void push(int x) {
      while(!st1.empty()) {
        st2.push(st1.top());
        st1.pop();
      }
      st1.push(x);

      while(!st2.empty()) {
        st1.push(st2.top());
        st2.pop();
      }
    }
    
    int pop() {
      int x = st1.top();
      st1.pop();
      return x;
    }
    
    int peek() {
      return st1.top();
    }
    
    bool empty() {
      return st1.empty();
    }
};


// Approach - 2 : push is less expensive now and pop and peek operations are more expensive than normal
class MyQueueA2 {
  public:
    stack<int> st1,st2;

    MyQueueA2() {
      // No neeeed
    }
    
    void push(int x) {
      st1.push(x);
    }
    
    int pop() {
      int x = peek();
      st2.pop();
      
      return x;
    }
    
    int peek() {
      if (st2.empty()) {
        while (!st1.empty()) {
          st2.push(st1.top());
          st1.pop();
        }
      }

      return st2.top();
    }
    
    bool empty() {
      return st1.empty() && st2.empty();
    }
};