#include <iostream>
#include <fstream>
#include <cstring>
#include <iomanip>
#include <cmath>

typedef struct student {
    char nume[21];
    int varsta;
    int m; //numar note
    float *note; //vector note
} Student;


float *alocareVector(int m);
void citire_fisier(Student*& studenti,int &N, int &K, const char *filename);
float calculMedie(Student s);
void swapStudenti(Student &a, Student &b);
void sortareStudenti(Student* studenti, int N);
void AfisareStudenti(Student* studenti, int N,int K,const char *filename);
void eliberareMemorie(Student* studenti, int N);
