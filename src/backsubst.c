#include "backsubst.h"
#include <stdio.h>

/**
 * Zwraca 0 - wsteczne podstawienie zakonczone sukcesem
 * Zwraca 1 - błąd dzielenia przez 0 (element na diagonalu = 0)
 * Zwraca 2 - błąd nieprawidłowych rozmiarów macierzy
 */

//funkcja backsubst przyjmuje wskaźniki na macierze
//macierz współczynników jest w postaci gornotrójkątnej

int  backsubst(Matrix *x, Matrix *mat, Matrix *b) {

	/* macierz x[r][1] - opisuje niewiadome
	 macierz mat[r][c] - współczynniki (w main.c nazywana A)
	 macierz   b[r][1] - wyniki */

	if (mat->r != mat->c || x->r != mat->r || b->r != mat->r || b->c != 1|| x->c != 1)
		return 2;
	

	for (int i = (x->r - 1); i > -1 ; i--)					/* funkcja zaczyna od ostatniego miejsca w ostatnim wierszu */
	{			
		double check = mat->data[i][i];

		for (int j = i - 1; j > -1; j--)
		{
			if (mat->data[j][i] != 0)				/* jeśli wspolczynnik w danym miejscu jest różny od zera, zostanie do niego sprowadzony */
			{							/* w przeciwnym przypadku nie ma potrzeby wprowadzać zmian.*/	
				if (check == 0)				
					return 1;				/* funkcja miałaby dzielić przez 0, więc zwraca 1 */
										 
				double dzielnik = -(mat->data[j][i]) / check;
					
				mat->data[j][i] += dzielnik * check;		/* odejmowane jest wykonywane tylko w zakresie komórki [j][i] i macierzy b, ponieważ */
				b->data[j][0] += dzielnik * b->data[i][0];	/* wartości na pozostałych miejscach w rzędzie [i] powinny wynosić 0. */
			}
		}
	}
		
	for (int i = 0; i < x->r; i++)
		x->data[i][0] = b->data[i][0]/mat->data[i][i];			/* elementy macierzy b mogą okazać się wielokrotnościami, więc przy wypełnianiu x
										 są dzielone przez współczynnik z macierzy mat. */

	return 0;
}


