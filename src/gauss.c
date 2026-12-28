#include "gauss.h"
#include<stdlib.h>
#include<stdio.h>

//Potęga -1 dla metody La Place'a
double pot(int p,int w){
    double wynik = 1;
    for(int i=0;i<w;i++) wynik*=p;
    return wynik;
}

//Wypełnienie minora dla det
void LaPlaceFill(Matrix *pom, Matrix *mat, int pomijana_kolumna){
    //Rozmiar minora w odniesieniu do mat się rozjeżdza w kolumnach.
    int g = 0;
    //Zawsze pomijamy pierwszy wiersz, dlatego i=1, nie 0.
    for(int i=1;i<mat->r;i++){
        g = 0;
        for(int j=0;j<mat->r;j++){
            if(j!=pomijana_kolumna){
                pom->data[i-1][g]=mat->data[i][j];
                g++;
            }else{
                continue;
                //Pomijając teraz g++ zapewnianiamy ciągłość danych w pom->data.
            }
        }
    }
}
//Funkcja det Wyznacza wyznacznik macierzy
//Jest rekurencyjna
double det(Matrix *mat){
    Matrix * pom;
    double wynik = 0;
    if(mat->r == 2){
        wynik = mat->data[0][0]*mat->data[1][1]-mat->data[0][1]*mat->data[1][0];
    }else{
        for(int i = 0; i < mat->r; i++){
            pom = createMatrix(mat->r-1,mat->r-1);
            LaPlaceFill(pom,mat,i);
            wynik+=mat->data[0][i]*det(pom)*pot(-1,i);
            freeMatrix(pom);
        }
    }
    return wynik;
}
//Czy macierz jest kwadratowa
int kwadrat(Matrix *mat){
    if(mat->r == mat->c) return 1; else return 0;
}

int osobliwosc(Matrix *mat,Matrix *b){
    if(kwadrat(mat)==1){
        if(det(mat)==0) return 1;
    }
    if(kwadrat(b)==1){
        if(det(b)==0) return 1;
    }
    return 0;
 }

//Odejmowanie,
//s - skalar wiersza O
//P - wiersz który jest zrównywany do 0
//O - wiersz którego skalar jest odejmowany od P, tak że mat[wP][wK] - s*mat[wO][kO] = 0
void odejmij(Matrix * mat, Matrix * b, int wP,int kP,int wO,int kO){
    double s;
    s = mat->data[wP][kP]/mat->data[wO][kO];
    printf("%lf\n",s);
    //W macierzy mat
    for(int j = kP; j < mat->r;j++){
        mat->data[wP][j] -= s * mat->data[wO][j];
    }
    //W rozszerzeniu, macierz b
    b->data[wP][0] -= s * b->data[wO][0];
}

//wartosc bezwzgledna

double absolute_value(double a)
{
	if (a >= 0)
		return a;
	else
		return a*(-1);
}

//Wybranie elementu głównego

void el_glowny(Matrix *mat, int n) 
	//funkcja przyjmuje macierz i rozpatrywaną kolumnę
{
	double max_mod = absolute_value(mat->dane[n][n]);
	int index = n;

	for (int i = n; i < mat->r; i++)
		if (absolute_value(mat->data[i][n]) > max_mod) { 
			max_mod = absolute_value(mat->data[i][n]);
			index = i;
		}

	/* jeśli moduł wartości [n][n] jest największy, element główny nie zmienia się
	 * w przeciwnym przypadku następuje zamiana wierszy */

	if (max_mod == absolute_value(mat->data[n][n])
		return;
	else
		for (int i = n; i < mat->c; i++)
		{ 
		double tmp = mat->dane[n][i];
		mat->dane[n][i] = mat->dane[index][i];
		mat->dane[index][i] = tmp;
		}
}

/**
 * Zwraca 0 - elimnacja zakonczona sukcesem
 * Zwraca 1 - macierz osobliwa - dzielenie przez 0
 */
int eliminate(Matrix *mat, Matrix *b){
    //Sprawdzenie poprawności macierzy, czy są osobliwe.
    if(osobliwosc(mat,b)==1){
        fprintf(stderr,"Błąd, jedna lub obie macierze są osobliwe! Wyznacznik macierzy 1: %f, macierzy 2:%f\n",det(mat),det(b));
    }

    //Tworzenie postaci dolnej trójkątnej
    for(int i = 0;i < mat->r; i++){
        Wybierz_eg(mat,i);
        for(int j = i+1; j < mat->r; j++){
            if(mat->data[j][i] != 0){
                odejmij(mat,j,i,i,i);
                //Testowe
                printToScreen(mat);
            }
        }

    }



    return 0;
}

