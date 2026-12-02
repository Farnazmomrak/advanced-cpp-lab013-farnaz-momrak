#include "project/sorting.h"

#include <algorithm>
#include <stdexcept>

std::vector<int> SortingAlgorithms::mergeSort(const std::vector<int> &values)
{
    std::vector<int> result(values);
    if (result.size() > 1)
    {
        mergeSortRecursive(result, 0, result.size() - 1);
    }
    return result;
}

std::vector<int> SortingAlgorithms::quickSort(const std::vector<int> &values)
{
    std::vector<int> result(values);
    if (result.size() > 1)
    {
        quickSortRecursive(result, 0, static_cast<int>(result.size()) - 1);
    }
    return result;
}

bool SortingAlgorithms::isSorted(const std::vector<int> &values)
{
    for (std::size_t i = 1; i < values.size(); ++i)
    {
        if (values[i - 1] > values[i])
        {
            return false;
        }
    }
    return true;
}

void SortingAlgorithms::mergeSortRecursive(std::vector<int> &values, std::size_t left, std::size_t right)
{
    if (left < right)
    {
        const std::size_t mid = left + (right - left) / 2;
        mergeSortRecursive(values, left, mid);
        mergeSortRecursive(values, mid + 1, right);
        merge(values, left, mid, right);
    }
}

void SortingAlgorithms::merge(std::vector<int> &values, std::size_t left, std::size_t mid, std::size_t right)
{
    std::vector<int> leftValues(values.begin() + left, values.begin() + mid + 1);
    std::vector<int> rightValues(values.begin() + mid + 1, values.begin() + right + 1);
    std::size_t leftIndex = 0;
    std::size_t rightIndex = 0;
    std::size_t resultIndex = left;

    while (leftIndex < leftValues.size() && rightIndex < rightValues.size())
    {
        if (leftValues[leftIndex] <= rightValues[rightIndex])
        {
            values[resultIndex++] = leftValues[leftIndex++];
        }
        else
        {
            values[resultIndex++] = rightValues[rightIndex++];
        }
    }

    while (leftIndex < leftValues.size())
    {
        values[resultIndex++] = leftValues[leftIndex++];
    }

    while (rightIndex < rightValues.size())
    {
        values[resultIndex++] = rightValues[rightIndex++];
    }
}

void SortingAlgorithms::quickSortRecursive(std::vector<int> &values, int low, int high)
{
    if (low < high)
    {
        const int pivotIndex = partition(values, low, high);
        quickSortRecursive(values, low, pivotIndex - 1);
        quickSortRecursive(values, pivotIndex + 1, high);
    }
}

int SortingAlgorithms::partition(std::vector<int> &values, int low, int high)
{
    const int pivot = values[high];
    int leftIndex = low;
    for (int rightIndex = low; rightIndex < high; ++rightIndex)
    {
        if (values[rightIndex] <= pivot)
        {
            std::swap(values[leftIndex], values[rightIndex]);
            ++leftIndex;
        }
    }
    std::swap(values[leftIndex], values[high]);
    return leftIndex;
}
