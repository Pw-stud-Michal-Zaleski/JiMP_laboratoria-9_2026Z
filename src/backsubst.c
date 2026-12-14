#include "backsubst.h"
/**
 * Zwraca 0 - wsteczne podstawienie zakonczone sukcesem
 * Zwraca 1 - błąd dzielenia przez 0 (element na diagonalu = 0)
 * Zwraca 2 - błąd nieprawidłowych rozmiarów macierzy
 */

//funkcja backsubst przyjmuje wskazniki na macierze
//macierz wspolczynnikow jest w postaci gornotrojkatnej

int  backsubst(Matrix *x, Matrix *mat, Matrix *b) {

	/* macierz x - macierz [x][1], ktora opisuje niewiadome
	macierz mat - macierz A, ktora opisuje wspolczynniki
	macierz b - macierz b - wyniki */

	if (mat->r != mat->c || x->r != mat->r || x->r != 1 || b->r != mat->r || b->c != 1)
		return 2;

	for (int i = (x->r - 1); i >= 0; i--)
	{			
		double check = mat->data[i][i];

		for (int j = i - 1; j >= 0; j--)
		{
			if (mat->data[j][i] != 0)			// jeśli wspolczynnik w danym miejscu jest różny od zera, zostanie do niego sprowadzony
			{
				if (check == 0)
					return 1;			//program zwraca 1 i konczy dzialanie, bo w przeciwnym przypadku mialby dzielic przez 0

				double dzielnik = mat->data[j][i] / check;
					
				for (int col = 0; col <= i; col++)
					mat->data[j][col] =- dzielnik * check;
				
				b->data[j][0] =- dzielnik * check;
			}
		}
	}
		
	for (int i = 0; i < x->r; i++) {
			
	x->data[i][0] = b->data[i][0];
				
	}

	return 0;
}


