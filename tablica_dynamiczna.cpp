#include <iostream> 
#include <chrono>

using namespace std; 

class DynamicArray{
private: 
    int* data; 
    int size; 
    int max_size; 

    void change_size(); 
public: 

    DynamicArray();     //konstruktor 
    ~DynamicArray();    //destruktor 

    void addFront(const int& e);       //dodawanie elementu na początek tablicy
    void removeFront();                //usuwanie elementu z początku tablicy 

    void addBack(const int& e);         //dodawanie elementu na koniec tablicy
    void removeBack();                  //usuwanie elementu z końca tablicy

    void addAt(int index, const int& e);    //dodawanie na wybrany indeks
    void removeAt(int index);               //usuwanie z wybranego indeksu

    int find(const int& value) const;       //wyszukiwanie elementu
}; 

//konstruktor
DynamicArray::DynamicArray(): data(nullptr), size(0), max_size(0)
{   } 

//destruktor 
DynamicArray::~DynamicArray(){
    delete[] data; 
}

//dodawanie na początek tablicy
void DynamicArray::addFront(const int& e){
    if(size == max_size){
        change_size();
    }

    for(int i = size; i > 0; i--){      //przesuwamy dane 
        data[i] = data[i-1];
    }

    data[0] = e; 
    size ++; 
}

//usuwanie z początku tablicy 
void DynamicArray::removeFront(){
    if(size > 1){

        for(int i = 0; i < size - 1; i++){
            data[i] = data[i+1];
        }

        size --; 
    }
}

//dodawanie elementu na koniec tablicy
void DynamicArray::addBack(const int& e){
   if(size == max_size){
        change_size();
    }

    data[size++] = e; 
}

//usuwanie elementu z końca tablicy 
void DynamicArray::removeBack(){
    if(size > 1){
        size--; 
    }
}

//dodawanie na wybrany indeks
void DynamicArray::addAt(int index, const int& e){
    if(index < 0 || index > size) return; 
    
    if(size == max_size){
        change_size();
    }

    for(int i = size; i > index; i--){
        data[i] = data[i-1]; 
    }

    size ++; 
    data[index] = e; 
}

//usuwanie z wybranego indeksu
void DynamicArray::removeAt(int index){
    if(index < 0 || index >= size) return;

    for(int i = index; i < size - 1; i++){
        data[i] = data[i+1];
    }

    size--;
}

//wyszukiwanie elementu
int DynamicArray::find(const int& value) const{
    for(int i = 0; i < size; i++){
        if(data[i] == value){
            return i;
        }
    }
    return -1; //jeśli nie znaleziono zwraca -1 
}


//podwajanie pojemności 
void DynamicArray::change_size(){
    if(max_size == 0){
        max_size = 1; 
    } else {
        max_size *= 2; 
    }

    int* newData = new int[max_size];   //alokacja nowej tablicy
    copy(data, data + size, newData);   //kopiowanie danych do nowej tablicy 
    delete[] data;                      //zwolnienie starej tablicy
    data = newData;                     //przypisanie wskaźnika nowej tablicy do danych

}


int main(){
    
    int sizes[] = {10, 100, 1000, 10000, 50000, 100000};
    const int reps = 100;       //ilość powtórzeń 

    for(int s : sizes){
        cout << "rozmiar tablicy: " << s << endl;

        DynamicArray array; 

        for(int i = 0; i < s; i++){         //wypenienie tablicy s elementami
            array.addBack(i);
        }

                long long total = 0; 

        for(int r = 0; r < reps; r++){

            auto start = chrono::high_resolution_clock::now(); //rozpoczęcie pomiaru 

            //dodawanie elementów 
            //array.addFront(123);
            //array.addBack(123);
            //array.addAt(s/2, 123);

            //usuwanie elementów
            //array.removeFront();
            //array.removeBack();
            //array.removeAt(s/2);

            //szukanie 
            //array.find(0);        // początek
            //array.find(s/2);      // środek
            //array.find(s-1);      // koniec
            array.find(-1);       // brak

            auto end = chrono::high_resolution_clock::now();

            total += chrono::duration_cast<chrono::nanoseconds>(end - start).count();       //sumujemy wszystkie pomiary 

            //przy testowaniu add:
            //array.removeBack();

            //przy testowaniu remove:
            //array.addBack(999);

        }

        cout << "Sredni czas: " << total / reps << " ns" << endl;

    }
    return 0; 
    
}