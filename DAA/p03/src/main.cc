#include <iostream>
#include <vector>

#include "../includes/sorter.h"
#include "../includes/algoritmos.h"

int main() {
  std::vector<int> data = {1, 3, 5, 2, 23, 33, 6, 4, 7, 8, 10};

  // Use MergeSort
  MergeSortSorter<int> mergeSorter;
  std::vector<int> sortedByMerge = mergeSorter.Sort(data);
  std::cout << "Sorted by Merge Sort: ";
  for (int i : sortedByMerge) {
    std::cout << i << " ";
  }
  std::cout << std::endl;

  std::cout << "Max Recursion Level: " << mergeSorter.GetMaxRecursionLevel()
            << std::endl;
  std::cout << "Total Recursive Calls: " << mergeSorter.GetTotalRecursiveCalls()
            << std::endl;

  // Use QuickSort
  QuickSortSorter<int> quickSorter;
  std::vector<int> sortedByQuick = quickSorter.Sort(data);
  std::cout << "Sorted by Quick Sort: ";
  for (int i : sortedByQuick) {
    std::cout << i << " ";
  }
  std::cout << std::endl;

  std::cout << "Max Recursion Level: " << quickSorter.GetMaxRecursionLevel()
            << std::endl;
  std::cout << "Total Recursive Calls: " << quickSorter.GetTotalRecursiveCalls()
            << std::endl;
  // Search for an element using BinarySearch
  int target = 7;
  BinarySearchAlgorithm<int> binarySearcher(target);
  std::vector<int> searchResult = binarySearcher.Execute(sortedByMerge);

  if (!searchResult.empty()) {
    std::cout << "Element " << target << " found at index " << searchResult[0]
              << "." << std::endl;
  } else {
    std::cout << "Element " << target << " not found." << std::endl;
  }

  int numDiscos = 3;
  HanoiTowers hanoi('A', 'C', 'B', numDiscos);  // Origen: A, Destino: C, Auxiliar: B
  std::vector<std::string> movimientos = hanoi.Solve(numDiscos, numDiscos);

  std::cout << "Movimientos para " << numDiscos << " discos:" << std::endl;
  for (const std::string& move : movimientos) {
    std::cout << move << std::endl;
  }
  
  return 0;
}