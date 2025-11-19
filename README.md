Manea Luca-Mihail 321AB

OS: Ubuntu 24.04
IDE: Visual Studio Code

Functia int main urmareste structura urmatoare:
    ->Declararea fisierelor de intrare si iesire ca fiind argv[1] respectiv arg[2]
    ->Declararea intregilor N(numarul total de studenti) si K(cati studenti se afiseaza in fisierul de iesire)
    ->Declararea unui vector gol de tip studenti ce respecta structura urmatoare scrisa in functions.h:
        1.Un nume de maxim 20 de litere
        2.Varsta de tip intreg
        3.m numarul de note
        4.Un vector de note cu valori reale ce va fi alocat dinamic
    ->Citim din fisier cu ajutorul functiei void citire_fisier(Student*& studenti,int &N, int &K, const char *filename); functie ce citeste pe rand N,K,primele 20 de litere ale unui nume, in cazul in care avem nume prea lungi, varsta, numarul de note si notele
    ->Sortarea studentilor cu ajutorul functiei void sortareStudenti(Student* studenti, int N); care sorteaza printr-un bubblesort conform cerintei, comparand mediile calculate cu ajutorul functiei float calculMedie(Student s); si interschimba pozitiile studentilor cu ajutorul functiei void swapStudenti(Student &a, Student &b);
    ->Afisarea studentilor cu ajutorul functiei void AfisareStudenti(Student* studenti, int N,int K,const char *filename); functie ce respecta afisarea sub forma unui tabel exact ca in cerinta
    ->Eliberarea memoriei cu functia void eliberareMemorie(Student* studenti, int N); care elibereaza fiecare element alocat dinamic pentru a nu exista scurgeri de memorie
