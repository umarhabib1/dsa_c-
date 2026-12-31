#include <iostream>
using namespace std;

class Node{
    public:
    int data;
    Node* next;
    Node* previous;

    Node(int val){
        data = val;
        next = nullptr;
        previous = nullptr;
    }
};

class DoublyList{
    Node* head;
    Node* tail;

    public:
    DoublyList(){
        head =tail = nullptr;
    }

    void push_front(int val){
        Node* newNode = new Node(val);
        if (head == nullptr && tail == nullptr)
        {
            head = tail = newNode;
            return;
        }else{
            (*newNode).next = head;
             (*head).previous = newNode;
             head = newNode;
        }
        
    }
    void pop_back(){
        
    }
    void Display(){
        Node* temp = head;
        while ((*temp).next != nullptr)
        {
            cout<<(*temp).data;
            temp = temp->next;
        }
        
    }
};


int main(){

}