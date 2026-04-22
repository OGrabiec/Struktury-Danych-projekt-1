#include <iostream> 
#include <chrono>

using namespace std; 

class Node{           
private: 
    int elem;              //zawartość elementu 
    Node* next;            //wskaźnik na następny element

    friend class LinkedList;
}; 

class LinkedList{
private: 
    Node* head;           //wskaźnik na "głowe" listy (pierwszy element)
    Node* tail;

public: 
    LinkedList();         //konstruktor
    ~LinkedList();        //destruktor

    bool empty() const;                 //czy lista jest pusta ? 
    const int& front() const;           //getter pierwszego elementu

    void addFront(const int& e);        //dodawanie na początek listy
    void removeFront();                //usuwanie elementu z początku listy 

    void addBack(const int& e);         //dodawanie na koniec listy
    void removeBack();                  //usuwanie elementu z końca listy

    void addAt(int index, const int& e);    //dodawanie na wybrany indeks
    void removeAt(int index);               //usuwanie z wybranego indeksu

    int find(const int& value) const;       //wyszukiwanie elementu
};

//konstruktor
LinkedList::LinkedList(): head(NULL), tail(NULL)     
{   }

//destruktor
LinkedList::~LinkedList(){              
    while (!empty()){
        removeFront(); 
    }  
}

//czy lista jest pusta ?
bool LinkedList::empty() const{           
    return head == NULL; 
}

//getter pierwszego elementu
const int& LinkedList::front() const{      
    return head -> elem; 
}

//dodawanie na początek listy
void LinkedList::addFront(const int& e){       
    Node* v = new Node;                         //utworzenie nowego węzła
    v -> elem = e;                              //przypisanie elementu do węzła
    v -> next = head;                           //ustawienie następnego elementu na obecną głowe
    head = v;                                   //aktualizujemy głowę listy na nowy węzeł 
}

//usuwanie elementu z początku listy
void LinkedList::removeFront(){
    Node* old = head;                         //zapisanie obecnej głowy 
    head = old -> next;                       // pominięcie starej głowy 
    delete old;                               // usunięcie dawnej głowy 
}

//dodawanie na koniec listy
void LinkedList::addBack(const int& e){
    Node* v = new Node;                        //utworzenia nowego węzłą
    v -> elem = e;                             //przypisanie elementu do węzła
    v -> next = NULL;                         

    if (empty()) {
        head = v;
        tail = v;
    } else {
        tail->next = v;
        tail = v;
    }
}

//usuwanie elementu z końca listy
void LinkedList::removeBack(){
    
    if (!head)                              //sprawdzenie czy lista nie jest pusta
        return; 
    else if (head == tail){                 //sprawdzenie czy ostatni element jest pierwszym
        delete head;                        //usunięcie pierwszego elementu
        head = NULL;                        //ustawienie head i tail na NULL
        tail = NULL;
        return;
    } else {
    Node* current = head;   
    while (current->next != tail) {         //przesunięcie na przedostatnie element
        current = current->next; 
    }

    delete tail;                            //ostatniusunięcie ostatniego elementu 
    tail = current;                         //aktualizacja wskaźnika ogona na przedostatni element
    tail->next = NULL;                      //ustawinie next nowego ogona na null
    }
}

//dodawanie na wybrany indeks
void LinkedList::addAt(int index, const int& e){
    if (index < 0) return;

    if (index == 0){
        addFront(e);
        if (tail == NULL) tail = head;
        return;
    }

    Node* current = head;
    int i = 0;

    while (current != NULL && i < index - 1){
        current = current->next;
        i++;
    }

    if (current == NULL) return;    //sprawdzenie czy indeks jest poza zakresem

    Node* v = new Node;
    v->elem = e;
    v->next = current->next;
    current->next = v;

    if (v->next == NULL)           //jeśli dodaliśmy na koniec, to ustawiamy nowy ogon
        tail = v;
}

//usuwanie z wybranego indeksu
void LinkedList::removeAt(int index){
    if (index < 0 || empty()) return;       

    if (index == 0){
        removeFront();
        if (head == NULL) tail = NULL;
        return;
    }

    Node* current = head;
    int i = 0;

    while (current->next != NULL && i < index - 1){
        current = current->next;
        i++;
    }

    if (current->next == NULL) return; // indeks poza zakresem

    Node* toDelete = current->next;
    current->next = toDelete->next;

    if (toDelete == tail) // jeśli usuwamy ostatni element
        tail = current;

    delete toDelete;
}

//wyszukiwanie elemnetu 
int LinkedList::find(const int& value) const {
    Node* current = head;
    int index = 0;

    while (current != NULL) {
        if (current->elem == value)
            return index;

        current = current->next;
        index++;
    }

    return -1;      //jeśli nie znaleziono zwraca -1 
}

int main(){

    int sizes[] = {10, 100, 1000, 10000, 50000, 100000};
    const int reps = 100;       //ilość powtórzeń 

    for(int s : sizes){
        cout << "rozmiar listy: " << s << endl; 

        LinkedList list; 

        for(int i = 0; i < s; i++){         //wypenienie listy s elementami 
            list.addBack(i);
        }

        long long total = 0; 

        for(int r = 0; r < reps; r++){

            auto start = chrono::high_resolution_clock::now(); //rozpoczęcie pomiaru 

            //dodawanie elementów 
            //list.addFront(123);
            //list.addBack(123);
            //list.addAt(s/2, 123);

            //usuwanie elementów
            //list.removeFront();
            //list.removeBack();
            //list.removeAt(s/2);

            //szukanie 
            //list.find(0);        // początek
            //list.find(s/2);      // środek
            //list.find(s-1);      // koniec
            //list.find(-1);       // brak

            auto end = chrono::high_resolution_clock::now();

            total += chrono::duration_cast<chrono::nanoseconds>(end - start).count();       //sumujemy wszystkie pomiary 

            //przy testowaniu add:
            //list.removeBack();

            //przy testowaniu remove:
            //list.addBack(999);

        }

        cout << "Sredni czas: " << total / reps << " ns" << endl;

    }
    
    return 0;
}