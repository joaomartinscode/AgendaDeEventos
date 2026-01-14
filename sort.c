
#include "sort.h"

void selectionsort(Item a[], int l, int r)
{
	int i, j;
	for (i = l; i < r; i++)
	{
		int min = i;
		for (j = i + 1; j <= r; j++)
			if (less(a[j], a[min])) min = j;
		exch(a[i], a[min]);
	}
}

void insertionsort(Item a[], int l, int r)
{
	int i, j;
	for (i = l + 1; i <= r; i++)
		for (j = i; j > l; j--)
			compexch(a[j - 1], a[j]);
}

void optimizedinsertionsort(Item a[], int l, int r) {
	int i;
	for (i = l + 1; i <= r; i++)
		compexch(a[l], a[i]);
	for (i = l + 2; i <= r; i++) {
		int j = i;
		Item v = a[i];
		while (less(v, a[j - 1])) {
			a[j] = a[j - 1];
			j--;
		}
		a[j] = v;
	}
}

void bubblesort(Item a[], int l, int r)
{
	int i, j;
	for (i = l; i < r; i++)
		for (j = r; j > i; j--)
			compexch(a[j - 1], a[j]);
}

void shellsort(Item a[], int l, int r)
{
	int h;
	for (h = 1; h <= (r - l) / 9; h = 3 * h + 1);
	for (; h > 0; h /= 3)
	{
		int i;
		for (i = l + h; i <= r; i++)
		{
			int j = i;
			Item v = a[i];
			while (j >= l + h && less(v, a[j - h]))
			{
				a[j] = a[j - h];
				j -= h;
			}
			a[j] = v;
		}
	}
}

int partition(Item a[], int l, int r)
{
	int i = l - 1, j = r;
	Item v = a[r];
	for (;;) {
		while (less(a[++i], v));
		while (less(v, a[--j])) if (j == l) break;
		if (i >= j) break;
		exch(a[i], a[j]);
	}
	exch(a[i], a[r]);
	return i;
}

void quicksort(Item a[], int l, int r)
{
	int i;
	if (r <= l) return;
	i = partition(a, l, r);
	quicksort(a, l, i - 1);
	quicksort(a, i + 1, r);
}

void optimizedquicksort(Item a[], int l, int r)
{
	int i;
	if (r <= l) return;
	exch(a[(l + r) / 2], a[r - 1]);
	compexch(a[l], a[r - 1]);
	compexch(a[l], a[r]);
	compexch(a[r - 1], a[r]);
	i = partition(a, l + 1, r - 1);
	optimizedquicksort(a, l, i - 1);
	optimizedquicksort(a, i + 1, r);
}

fixUp(Item a[], int k)
{
	while (k > 1 && less(a[k / 2], a[k]))
	{
		exch(a[k], a[k / 2]); k = k / 2;
	}
}

fixDown(Item a[], int k, int N)
{
	int j;
	while (2 * k <= N)
	{
		j = 2 * k;
		if (j < N && less(a[j], a[j + 1])) j++;
		if (!less(a[k], a[j])) break;
		exch(a[k], a[j]); k = j;
	}
}

void heapsort(Item a[], int l, int r)
{
	int k, N = r - l + 1;
	Item* pq = a + l - 1;
	for (k = N / 2; k >= 1; k--)
		fixDown(pq, k, N);
	while (N > 1) {
		exch(pq[1], pq[N]);
		fixDown(pq, 1, --N);
	}
}
