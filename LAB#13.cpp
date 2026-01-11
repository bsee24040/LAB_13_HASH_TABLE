#include <iostream>
using namespace std;
// golobal setting
#define tab_s 10//intialize table setting

//i making struct to make node
struct node {
    int key;//values
    node* next;//moving next
};//hash table
int hashtable[tab_s];// for probing methods
bool deletedslot[tab_s];// to identify deleted slots
node* chaintable[tab_s];// for linkedlist method or chaninig
int method; //1chaining 2linear 3quardatic 4double
//hash functions
int hash1(int key) {
    return key % tab_s;}
//function for double hashing
int hash2(int key) {
    return 7 - (key % 7);}
//intial table
void initialize() {
    for (int i = 0; i < tab_s; i++) {//making loop to store values
        hashtable[i] = -1;
        deletedslot[i] = false;
        chaintable[i] = NULL;
  }}
//insert
void insertKey(int key) {
    int index = hash1(key);
//chaning
    if (method == 1) {
        node* newNode = new node;//making new node
        newNode->key = key;//newnode value =new value
        newNode->next = chaintable[index];
        chaintable[index] = newNode;
        return;
    }//open adderesed 
    for (int i = 0; i < tab_s; i++) {
        int probe;
        if (method == 2) // linear
            probe = (index + i) % tab_s;
        else if (method == 3) // quadratic
            probe = (index + i * i) % tab_s;
        else // double hashing
            probe = (index + i * hash2(key)) % tab_s;
        if (hashtable[probe] == -1 || deletedslot[probe]) {
            hashtable[probe] = key;
            deletedslot[probe] = false;
            return;
    }}
    cout << "Hash table is full" << endl;}
//search logic
bool searchKey(int key) {
    int index = hash1(key);
    if (method == 1) {
        node* temp = chaintable[index];//making new variable to store values
        while (temp != nullptr) {
            if (temp->key == key)
                return true;
            temp = temp->next;
        }return false;}
    for (int i = 0; i < tab_s; i++) {
        int probe;
        if (method == 2)//linear
            probe = (index + i) % tab_s;
        else if (method == 3)//quardatic
            probe = (index + i * i) % tab_s;
        else
            probe = (index + i * hash2(key)) % tab_s;
        if (hashtable[probe] == -1 && !deletedslot[probe])
            return false;
        if (hashtable[probe] == key)
            return true;}
    return false;}
//delete logic 
void deleteKey(int key) {
    int index = hash1(key);
    if (method == 1) {
        node* temp = chaintable[index];//making variable to store values
        node* prev = nullptr;
        while (temp != nullptr) {//check
            if (temp->key == key) {
             if (prev == NULL)
             chaintable[index] = temp->next;
        else
          prev->next = temp->next;
           delete temp;
                cout << "Key deleted" << endl;
         return;}
            prev = temp;
            temp = temp->next;}
        cout << "Key not found" << endl;
        return;}
    for (int i = 0; i < tab_s; i++) {
        int probe;
        if (method == 2)
            probe = (index + i) % tab_s;
        else if (method == 3)
            probe = (index + i * i) % tab_s;
        else
            probe = (index + i * hash2(key)) % tab_s;
        if (hashtable[probe] == key) {
            hashtable[probe] = -1;
            deletedslot[probe] = true;
            cout << "Key deleted" << endl;
            return;}}
    cout << "Key not found" << endl;}
//display function making
void display() {
    if (method == 1) {
        for (int i = 0; i < tab_s; i++) {
            cout << i << ": ";
      node* temp = chaintable[i];
        while (temp != nullptr) {
           cout << temp->key << " -> ";
                temp = temp->next; }
            cout << "null" << endl;}}
    else {
        for (int i = 0; i < tab_s; i++) {
            cout << i << ": ";
            if (hashtable[i] == -1)
                cout << "empty";
            else
                cout << hashtable[i];
            cout << endl;}}}
int main() {
    initialize();

    cout << "Choose collision handling method:\n";
    cout << "1. Chaining\n";
    cout << "2.linear \n";
    cout << "3.Quardatic \n";
    cout << "4.double  \n";
    cout << "Enter your choice: ";
    cin >> method;
    int choice, key;
    do {
        cout << "1.insert\n";
        cout << "2.Search \n";
        cout << "3.delete \n";
        cout << "4.display \n";
        cout << "5.Exit \n";
        cout << "Enter your choice: \n";
        cin >> choice;
        switch (choice) {
        case 1:
           cout << "Enter key: ";
           cin >> key;
           insertKey(key);
           break;
      case 2:
        cout << "Enter key: ";
         cin >> key;
           if (searchKey(key))
             cout << "Key found" << endl;
           else
            cout << "Key not found" << endl;
          break;
        case 3:
            cout << "Enter key: ";
            cin >> key;
            deleteKey(key);
            break;
        case 4:
            display();
            break;
        }} while (choice != 0);
    return 0;}
