// LIFO
#include <bits/stdc++.h>
using namespace std;

// Implementation using Array
class StackArr {
  public:
    int st[50];
    int top = -1;

    void push(int el) {
      if(isFull()) {
        cout << "Stack is full\n";
      }
      else {
        st[++top] = el;
      }
    }

    int peek() {
      if(isEmpty()) {
        cout << "Stack is empty\n";
        return -1;
      }
      return st[top];
    }

    int pop() {
      if(isEmpty()) {
        cout << "Stack is empty\n";
        return -1;
      }
      
      int x = st[top];
      top--;
      return x;
    }

    bool isEmpty() {
      return top == -1;
    }

    bool isFull() {
      return top == 49;
    }
};

int main() {
  StackArr s;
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


// Implementation using LL
struct Node {
  int data;
  Node* next;
  Node(int val) : data(val), next(nullptr) {}
};

class StackLL {
  public:
    Node* top = nullptr;
    int size = 0;

  void push(int el) {
    Node* newNode = new Node(el);
    newNode->next = top; // Point new node to current top
    top = newNode; // Move top to new node
    size++;
  }

  int pop() {
    if (isEmpty()) {
      cout << "Stack is empty\n";
      return -1;
    }
    Node* temp = top;
    int poppedVal = temp->data;
    top = top->next;     // Move top down
    delete temp;         // Free memory to avoid leaks
    size--;
    return poppedVal;
  }

  int peek() {
    if (isEmpty()) {
      cout << "Stack is empty\n";
      return -1;
    }
    return top->data;
  }

  bool isEmpty() {
    return top == nullptr;
  }
};

int main() {
  StackLL s;
  cout << "Empty: " << s.isEmpty() << "\n"; // 1
  s.push(10);
  s.push(20);
  s.push(30);
  cout << "Peek: " << s.peek() << "\n";     // 30
  cout << "Pop: " << s.pop() << "\n";       // 30
  cout << "Peek: " << s.peek() << "\n";     // 20
}


// Implementing stack using queue
class MyStack {
  public:
  queue<int> q;

    MyStack() {
      // No neeeed
    }
    
    // T = O(n)
    void push(int x) {
      int s = q.size();
      q.push(x);

      for(int i = 0; i < s; i++) {
          q.push(q.front());
          q.pop();
      }
    }
    
    int pop() {
      int x = q.front();
      q.pop();
      return x;
    }
    
    int top() {
      return q.front();
    }
    
    bool empty() {
      return q.empty();
    }
};

/**
 * Your MyStack object will be instantiated and called as such:
 * MyStack* obj = new MyStack();
 * obj->push(x);
 * int param_2 = obj->pop();
 * int param_3 = obj->top();
 * bool param_4 = obj->empty();
 */