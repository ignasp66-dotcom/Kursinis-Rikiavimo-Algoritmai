#include iostream
#include vector
#include algorithm
#include random
#include chrono

using namespace std;
using namespace chrono;

 Struktūra rezultatams saugoti
struct SortStats
{
    long long comparisons = 0;
    long long swaps = 0;
};

 --------------------------------------------------
 INSERTION SORT
 --------------------------------------------------

void insertionSort(vectorint& arr, SortStats& stats)
{
    int n = arr.size();

    for (int i = 1; i  n; i++)
    {
        int key = arr[i];
        int j = i - 1;

        while (j = 0)
        {
            stats.comparisons++;

            if (arr[j]  key)
            {
                arr[j + 1] = arr[j];
                stats.swaps++;
                j--;
            }
            else
            {
                break;
            }
        }

        arr[j + 1] = key;
    }
}

 --------------------------------------------------
 MERGE SORT
 --------------------------------------------------

void merge(vectorint& arr,
           int left,
           int mid,
           int right,
           SortStats& stats)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;

    vectorint L(n1);
    vectorint R(n2);

    for (int i = 0; i  n1; i++)
        L[i] = arr[left + i];

    for (int j = 0; j  n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0;
    int j = 0;
    int k = left;

    while (i  n1 && j  n2)
    {
        stats.comparisons++;

        if (L[i] = R[j])
        {
            arr[k] = L[i];
            i++;
        }
        else
        {
            arr[k] = R[j];
            j++;
        }

        stats.swaps++;
        k++;
    }

    while (i  n1)
    {
        arr[k] = L[i];
        stats.swaps++;
        i++;
        k++;
    }

    while (j  n2)
    {
        arr[k] = R[j];
        stats.swaps++;
        j++;
        k++;
    }
}

void mergeSort(vectorint& arr,
               int left,
               int right,
               SortStats& stats)
{
    if (left  right)
    {
        int mid = left + (right - left)  2;

        mergeSort(arr, left, mid, stats);
        mergeSort(arr, mid + 1, right, stats);

        merge(arr, left, mid, right, stats);
    }
}

 --------------------------------------------------
 DUOMENŲ GENERAVIMAS
 --------------------------------------------------

vectorint generateRandomData(int size)
{
    vectorint data(size);

    random_device rd;
    mt19937 gen(rd());

    uniform_int_distribution dist(1, 100000);

    for (int i = 0; i  size; i++)
    {
        data[i] = dist(gen);
    }

    return data;
}

vectorint generateSortedData(int size)
{
    vectorint data(size);

    for (int i = 0; i  size; i++)
    {
        data[i] = i;
    }

    return data;
}

vectorint generateReverseData(int size)
{
    vectorint data(size);

    for (int i = 0; i  size; i++)
    {
        data[i] = size - i;
    }

    return data;
}

 --------------------------------------------------
 TESTAVIMO FUNKCIJOS
 --------------------------------------------------

void testInsertionSort(vectorint data)
{
    SortStats stats;

    auto start = high_resolution_clocknow();

    insertionSort(data, stats);

    auto end = high_resolution_clocknow();

    auto duration =
        duration_castmicroseconds(end - start);

    cout  nINSERTION SORTn;
    cout  Laikas 
          duration.count()
           mikrosek.n;

    cout  Palyginimai 
          stats.comparisons
          n;

    cout  Perkelimai 
          stats.swaps
          n;
}

void testMergeSort(vectorint data)
{
    SortStats stats;

    auto start = high_resolution_clocknow();

    mergeSort(data,
              0,
              data.size() - 1,
              stats);

    auto end = high_resolution_clocknow();

    auto duration =
        duration_castmicroseconds(end - start);

    cout  nMERGE SORTn;
    cout  Laikas 
          duration.count()
           mikrosek.n;

    cout  Palyginimai 
          stats.comparisons
          n;

    cout  Perkelimai 
          stats.swaps
          n;
}

 --------------------------------------------------
 MAIN
 --------------------------------------------------

int main()
{
    int size;

    cout  Iveskite elementu kieki ;
    cin  size;

    cout  n1 - Atsitiktiniai duomenys;
    cout  n2 - Surikiuoti duomenys;
    cout  n3 - Atvirksciai surikiuoti duomenys;
    cout  nPasirinkimas ;

    int choice;
    cin  choice;

    vectorint data;

    switch (choice)
    {
        case 1
            data = generateRandomData(size);
            break;

        case 2
            data = generateSortedData(size);
            break;

        case 3
            data = generateReverseData(size);
            break;

        default
            cout  Neteisingas pasirinkimas.;
            return 0;
    }

    testInsertionSort(data);
    testMergeSort(data);

    return 0;
}