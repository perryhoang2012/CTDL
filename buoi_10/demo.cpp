#include <iostream>
#include <ostream>
#include <time.h>
using namespace std;

// tìm vị trí của phần tử nhỏ nhất
void selectionSort(int a[], int n)
{
    for (int i = 0; i < n-1; i++)
    {
        int m = i;
        for (int j = i+1; j < n; j++)
        {
            if (a[j] < a[m])
                m = j;
        }

        if (m != i){
            swap(a[i], a[m]);
        }
    }
}

void insertionSort(int a[], int n)
{
    for (int i = 1; i < n; i++)
    {
        int item = a[i];
        int j;
        for (j = i-1; j >= 0; j--)
        {
            if (a[j] < item)
                break;

            a[j+1] = a[j];
        }
        a[j+1] = item;
    }
}

void inMang(int a[], int n){
    for (int i = 0; i < n; i++){
        cout << a[i] << " ";
    }
    cout <<endl <<endl;
}

void timeSelectionSort(int a[], int n)
{
    clock_t start = clock();
    selectionSort(a, n);
    clock_t end = clock();
    double time = (double)(end - start) / CLOCKS_PER_SEC;
    cout << "thoi gian thuc hien: " << time << endl;
}

void timeInsertionSort(int a[], int n)
{
    clock_t start = clock();
    insertionSort(a, n);
    clock_t end = clock();
    double time = (double)(end - start) / CLOCKS_PER_SEC;
    cout << "thoi gian thuc hien: " << time << endl;
}

int main()
{

  int a[] = { 5, 7, 8,2,3,9,4,1, 6};
  int n = 9;

  inMang(a, n);
  cout << "Selection Sort" << endl; 
  timeSelectionSort(a, n);

  cout << "Insertion Sort" << endl;
  timeInsertionSort(a, n);
  inMang(a, n);

  return 0;
}