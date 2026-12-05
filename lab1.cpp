#include <iostream>
#include <cstdlib> 
#include <ctime>   
#include <string>

using namespace std;

const int ALPHABET_SIZE = 26;
const char START_CHAR = 'a';

struct Node {
    char data;
    Node* next;
    Node(char val) : data(val), next(nullptr) {}
};

void clearList(Node*& head) {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

void addToList(Node*& head, char val) {
    Node* curr = head;
    while (curr != nullptr) {
        if (curr->data == val) return;
        curr = curr->next;
    }
    Node* newNode = new Node(val);
    newNode->next = head;
    head = newNode;
}

void solveBitArray(const bool A[], const bool B[], const bool C[], const bool D[], bool Res[]) {
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        Res[i] = (A[i] || B[i] || C[i]) && !D[i];
    }
}

void solveElementArray(const char A[], int sizeA, const char B[], int sizeB, 
                       const char C[], int sizeC, const char D[], int sizeD, 
                       char Res[], int &sizeRes) {
    sizeRes = 0;
    
    auto inD = [&](char ch) {
        for (int i = 0; i < sizeD; i++) if (D[i] == ch) return true;
        return false;
    };
    
    auto addUnique = [&](char ch) {
        if (inD(ch)) return; 
        for (int i = 0; i < sizeRes; i++) if (Res[i] == ch) return; 
        Res[sizeRes++] = ch;
    };

    for (int i = 0; i < sizeA; i++) addUnique(A[i]);
    for (int i = 0; i < sizeB; i++) addUnique(B[i]);
    for (int i = 0; i < sizeC; i++) addUnique(C[i]);
}

Node* solveLinkedList(Node* A, Node* B, Node* C, Node* D) {
    Node* Res = nullptr;

    auto inD = [](Node* head, char val) {
        while (head != nullptr) {
            if (head->data == val) return true;
            head = head->next;
        }
        return false;
    };

    Node* lists[] = {A, B, C};
    for (int i = 0; i < 3; i++) {
        Node* curr = lists[i];
        while (curr != nullptr) {
            if (!inD(D, curr->data)) {
                addToList(Res, curr->data);
            }
            curr = curr->next;
        }
    }
    return Res;
}

unsigned int solveBitWord(unsigned int A, unsigned int B, unsigned int C, unsigned int D) {
    return (A | B | C) & (~D);
}

void generateBitArray(bool arr[], int power) {
    for (int i = 0; i < ALPHABET_SIZE; i++) arr[i] = false;
    if (power > 26) power = 26;
    int count = 0;
    while (count < power) {
        int idx = rand() % 26;
        if (!arr[idx]) {
            arr[idx] = true;
            count++;
        }
    }
}

void printBitArray(const bool arr[]) {
    cout << "{ ";
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (arr[i]) cout << (char)(START_CHAR + i) << " ";
    }
    cout << "}\n";
}

int main() {
    srand(time(0));
    cout << "--- DEMONSTRACIYA RABOTY CHETYREH METODOV MNOZHESTV ---\n\n";

    bool bitA[26] = {true, true, true, false}, bitB[26] = {false, false, true, true}, 
         bitC[26] = {false, false, false, false, true}, bitD[26] = {false, false, true};
    bool bitRes[26] = {false};

    char arrA[26] = {'a', 'b', 'c'}; int sA = 3;
    char arrB[26] = {'c', 'd'};      int sB = 2;
    char arrC[26] = {'e'};           int sC = 1;
    char arrD[26] = {'c'};           int sD = 1;
    char arrRes[26];                 int sRes = 0;

    Node* listA = nullptr; addToList(listA, 'c'); addToList(listA, 'b'); addToList(listA, 'a');
    Node* listB = nullptr; addToList(listB, 'd'); addToList(listB, 'c');
    Node* listC = nullptr; addToList(listC, 'e');
    Node* listD = nullptr; addToList(listD, 'c');

    unsigned int wordA = (1 << 0) | (1 << 1) | (1 << 2); 
    unsigned int wordB = (1 << 2) | (1 << 3);            
    unsigned int wordC = (1 << 4);                       
    unsigned int wordD = (1 << 2);                       

    cout << "Hotite vvesti mnozhestvo D s klaviatury vruchnuyu? (y/n): ";
    char choice;
    cin >> choice;
    if (choice == 'y' || choice == 'Y') {
        cout << "Vvedite stroku iz strochnyh latinskih bukv dlya mnozhestva D (naprimer, 'cde'): ";
        string input;
        cin >> input;
        
        for(int i=0; i<26; i++) bitD[i] = false;
        sD = 0;
        clearList(listD);
        wordD = 0;

        for(char ch : input) {
            if(ch >= 'a' && ch <= 'z') {
                int idx = ch - 'a';
                bitD[idx] = true;
                arrD[sD++] = ch;
                addToList(listD, ch);
                wordD |= (1 << idx);
            }
        }
    }

    clock_t start, end;
    double time_taken;

    start = clock();
    solveBitArray(bitA, bitB, bitC, bitD, bitRes);
    end = clock();
    time_taken = double(end - start) / CLOCKS_PER_SEC;
    cout << "\n1. Bitovy massiv. Rezultat: "; printBitArray(bitRes);
    cout << "   Vremya scheta: " << fixed << time_taken << " sek.\n";

    start = clock();
    solveElementArray(arrA, sA, arrB, sB, arrC, sC, arrD, sD, arrRes, sRes);
    end = clock();
    time_taken = double(end - start) / CLOCKS_PER_SEC;
    cout << "2. Massiv elementov. Rezultat: { ";
    for(int i=0; i<sRes; i++) cout << arrRes[i] << " ";
    cout << "}\n   Vremya scheta: " << time_taken << " sek.\n";

    start = clock();
    Node* listRes = solveLinkedList(listA, listB, listC, listD);
    end = clock();
    time_taken = double(end - start) / CLOCKS_PER_SEC;
    cout << "3. Svyazny spisok. Rezultat: { ";
    Node* curr = listRes;
    while(curr != nullptr) { cout << curr->data << " "; curr = curr->next; }
    cout << "}\n   Vremya scheta: " << time_taken << " sek.\n";

    start = clock();
    unsigned int wordRes = solveBitWord(wordA, wordB, wordC, wordD);
    end = clock();
    time_taken = double(end - start) / CLOCKS_PER_SEC;
    cout << "4. Bitovoe slovo. Rezultat: { ";
    for(int i=0; i<26; i++) { if(wordRes & (1 << i)) cout << (char)('a' + i) << " "; }
    cout << "}\n   Vremya scheta: " << time_taken << " sek.\n";

    cout << "\n--- Generaciya mnozhestva zadannoy moschnosti N = 10 ---\n";
    bool genA[26];
    generateBitArray(genA, 10);
    cout << "Sgenerirovannoe mnozhestvo: ";
    printBitArray(genA);

    clearList(listA); clearList(listB); clearList(listC); clearList(listD); clearList(listRes);

    return 0;
}
