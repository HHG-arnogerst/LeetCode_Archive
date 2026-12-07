
#define BUFFER100 100


int EvenOrOdd(int val) {
    if ((val & 1) == 0)
        return 1;
    return 0;
}

void mergeArrays(int *arr1, int sizeArr1, int *arr2, int sizeArr2, int *destArr, int sizeDest) {
    int idx = 0;

    for (int i = 0; i < sizeArr1; i++) {
        destArr[idx] = arr1[i];
        idx++;
    }
    for (int j = 0; j < sizeArr2; j++) {
        destArr[idx] = arr2[j];
        idx++;
    }
}

double medianOfArray(int *arr, int size) {
    double res = 0;
    double num1 = 0;
    double num2 = 0;
    if (size <= 0)
        return 0.0;
    if (EvenOrOdd(size) == 1)
        goto EVEN;
    else
        goto ODD;

    EVEN:

        num1 = arr[size / 2 - 1];
    num2 = arr[size / 2];
    res = (
              num1 + num2
          ) / 2.0;
    return res;

    ODD:
        res = arr[size / 2];
    return res;
}

void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[min])
                min = j;
        }
        if (min != i) {
            int temp = arr[min];
            arr[min] = arr[i];
            arr[i] = temp;
        }
    }
}


double findMedianSortedArrays(int* nums1, int nums1Size, int* nums2, int nums2Size) {
    int totalSize  = nums1Size + nums2Size;
    int arr[totalSize];
    mergeArrays(nums1,nums1Size,nums2,nums2Size,arr,totalSize);
    selectionSort(arr,totalSize);

    double res =  medianOfArray(arr,totalSize);
    return res;

}
