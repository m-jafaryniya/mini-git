#include "structures/Sorting.h"

void insertionSort(DynArray<std::string> &arr) {
    for (int i = 0; i < arr.size(); i++) {
        std::string key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

static void mergeRec(DynArray<Commit*>& a, DynArray<Commit*>& tmp, int lo, int hi) {
    if (hi - lo < 2 ) return;
    int mid = lo + (hi - lo) / 2;
    mergeRec(a, tmp, lo, mid);
    mergeRec(a, tmp, mid, hi);

    int i = lo, j = mid, k = lo;
    while (i < mid && j < hi) {
        if (a[i]->timestamp <= a[j]->timestamp) tmp[k++] = a[i++];
        else tmp[k++] = a[j++];
    }
    while (i < mid) tmp[k++] = a[i++];
    while (j < hi) tmp[k++] = a[j++];
    for (k = lo; k < hi; k++) a[k] = tmp[k];
}

void mergeSortCommits(DynArray<Commit *> &arr) {
    DynArray<Commit*> tmp;
    for (int i = 0; i < arr.size(); i++) {
        tmp.push_back(nullptr);
    }
    mergeRec(arr, tmp, 0, arr.size());
}

void radixSortFilesBySize(DynArray<StagedFile> &arr) {
    int n = arr.size();
    if (n < 2) return;

    long long mx = arr[0].size;
    for (int i = 1; i < n; i++) {
        if (arr[i].size > mx) mx = arr[i].size;
    }

    DynArray<StagedFile> out;
    for (int i = 0; i < n; i++) {
        out.push_back(StagedFile());
    }

    for (long long exp = 1; mx / exp > 0; exp *= 10) {
        int cnt[10] = {0};
        for (int i = 0; i < n; i++) cnt[(arr[i].size / exp) % 10]++;
        for (int d = 1; d < 10; d++) {
            cnt[d] += cnt[d-1];
        }
        for (int i = n-1; i>=0; i--) {
            int d = (arr[i].size / exp) % 10;
            out[--cnt[d]] = arr[i];
        }
        for (int i = 0; i < n; i++) arr[i] = out[i];
    }
}