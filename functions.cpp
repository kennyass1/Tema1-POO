#include "functions.h"
#include <cstdlib>
#include <limits>

float *alocareVector(int m) {
    float *vector = new float[m];
    if(vector == NULL) {
        std::cerr << "Eroare la alocarea memoriei!" << std::endl;
        exit(1);
    }
    return vector;
}

void citire_fisier(Student*& studenti,int &N, int &K, const char *filename) {
    std::ifstream inFile(filename);

    if (!inFile) {
        std::cerr << "Eroare la deschiderea fisierului!" << std::endl;
        return;
    }

    inFile >> N >> K;
    studenti = new Student[N];

    for(int i = 0; i < N; i++) {
        inFile >> std::setw(21) >> studenti[i].nume; //Citirea numelui
        inFile.ignore(std::numeric_limits<std::streamsize>::max(), ' '); //Ignoram restul de caractere pana la spatiu sau newline
        inFile >> studenti[i].varsta >> studenti[i].m; //Citirea varstei si numarului de note

        studenti[i].note = alocareVector(studenti[i].m);

        for(int j = 0; j < studenti[i].m; j++) {
            inFile >> studenti[i].note[j]; //Citirea notelor
        }
    }


    inFile.close();
}

float calculMedie(Student s) {
    float suma = 0.0;
    for(int i = 0; i < s.m; i++) {
        suma += s.note[i];
    }
    return std::round(suma / s.m * 100) / 100;
}

void swapStudenti(Student &a, Student &b) {
    Student aux = a;
    a = b;
    b = aux;
}

void sortareStudenti(Student* studenti, int N) {
    bool ok = true;
    do {
        ok = true;
        for (int i = 0; i < N - 1; i++) {
            float medie1 = calculMedie(studenti[i]);
            float medie2 = calculMedie(studenti[i + 1]);
            
            // Cazul 1: Sorteaza dupa medie (descrescator)
            if (medie1 < medie2) {
                swapStudenti(studenti[i], studenti[i + 1]);
                ok = false;
            } 
            // Cazul 2: Daca mediile sunt egale, sorteaza dupa nume (alfabetic)
            else if (medie1 == medie2) {
                if (strcmp(studenti[i].nume, studenti[i + 1].nume) > 0) {
                    swapStudenti(studenti[i], studenti[i + 1]);
                    ok = false;
                }
                // Cazul 3: Daca si numele sunt egale, sorteaza dupa varsta (crescator)
                else if (strcmp(studenti[i].nume, studenti[i + 1].nume) == 0) {
                    if (studenti[i].varsta > studenti[i + 1].varsta) {
                        swapStudenti(studenti[i], studenti[i + 1]);
                        ok = false;
                    }
                }
            }
        }
    } while (!ok);
}

void AfisareStudenti(Student* studenti, int N, int K, const char *filename) {

    std::ofstream outFile(filename);

    if (!outFile) {
        std::cerr << "Eroare la deschiderea fisierului!" << std::endl;
        return;
    }

    outFile << "+----------------------+--------+-------+" << std::endl;
    outFile << "| Nume                 | Varsta | Medie |" << std::endl;
    outFile << "+----------------------+--------+-------+" << std::endl;

    for (int i = 0; i < K && i < N; i++) {
        outFile << "| " << std::left << std::setw(20) << studenti[i].nume << " ";
        outFile << "| " << std::left << std::setw(6) << studenti[i].varsta; 
        outFile << " | " << std::left << std::setw(5) << std::fixed << std::setprecision(2) << calculMedie(studenti[i]);
        outFile << " |" << std::endl;
    }

    if(K > 0) {
        outFile << "+----------------------+--------+-------+" << std::endl;
    }

    outFile.close();
}

void eliberareMemorie(Student* studenti, int N) {
    for(int i = 0; i < N; i++) {
        delete[] studenti[i].note; //Eliberarea memoriei pentru notele fiecarui student
    }
    delete[] studenti; //Eliberarea memoriei pentru vectorul de studenti
}