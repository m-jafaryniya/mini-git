
#ifndef MINI_GIT_SORTING_H
#define MINI_GIT_SORTING_H

#include <string>
#include "DynArray.h"
#include "StagedFile.h"
#include "Commit.h"

//Basic O(n^2): branch names, alphabetical.
void insertionSort(DynArray<std::string> &arr);

//O(n logn), stable: commits by timestamp ascending.
void mergeSortCommits(DynArray<Commit*> &arr);

//Linear O(d*(n+k)): files by size ascending (LSD radix, base 10, each digit pass is a counting sort)
void radixSortFilesBySize(DynArray<StagedFile> &arr);

#endif //MINI_GIT_SORTING_H