#include <iostream>
#include <fstream>
#include <cstring>
#include <iomanip>
#include <cmath>
#include "functions.h"

int main(int argc, char* argv[]) {

    if (argc < 3) {
        std::cerr << "Utilizare: " << argv[0] << " <inputFile> <outputFile>" << std::endl;
        return 1;
    }

    const char *inputFile = argv[1];
    const char *outputFile = argv[2];

    int N, K;

    Student *studenti = nullptr;

    citire_fisier(studenti, N, K, inputFile);

    sortareStudenti(studenti, N);

    AfisareStudenti(studenti, N, K, outputFile);
    
    // Eliberarea memoriei alocate pentru notele studentilor
    eliberareMemorie(studenti, N);
    return 0;
}