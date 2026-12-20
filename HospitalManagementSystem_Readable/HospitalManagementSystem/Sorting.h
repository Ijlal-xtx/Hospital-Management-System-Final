#pragma once
#include "Patient.h"
// Sort a temporary array of pointers, leaving the patient linked list unchanged.
class PatientAlgorithms
{
public:
    static void insertionSortByAge(Patient **arr, int size)
    {
        for (int i = 1; i < size; i++)
        {
            Patient *key = arr[i];
            int j = i - 1;
            while (j >= 0 && arr[j]->age > key->age)
            {
                arr[j + 1] = arr[j];
                j--;
            }
            arr[j + 1] = key;
        }
    }
    static void insertionSortByID(Patient **arr, int size)
    {
        for (int i = 1; i < size; i++)
        {
            Patient *key = arr[i];
            int j = i - 1;
            while (j >= 0 && arr[j]->id > key->id)
            {
                arr[j + 1] = arr[j];
                j--;
            }
            arr[j + 1] = key;
        }
    }
    static Patient *binarySearch(Patient **arr, int size, int id)
    {
        int left = 0, right = size - 1;
        while (left <= right)
        {
            int middle = (left + right) / 2;
            if (arr[middle]->id == id)
                return arr[middle];
            if (arr[middle]->id < id)
                left = middle + 1;
            else
                right = middle - 1;
        }
        return nullptr;
    }
};
