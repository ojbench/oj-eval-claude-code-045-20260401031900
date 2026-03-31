#include <cstdio>
#include <iostream>
using namespace std;

const int MAXN = 500005;

// Max heap for floors we need to go down to (stores negative values to use as max heap)
struct MaxHeap {
    int arr[MAXN];
    int cnt;

    MaxHeap() {
        cnt = 0;
    }

    void push(int x) {
        arr[++cnt] = x;
        int i = cnt, j = cnt >> 1;
        while (j > 0) {
            if (arr[j] < arr[i]) {
                int tmp = arr[i];
                arr[i] = arr[j];
                arr[j] = tmp;
                i = j;
                j >>= 1;
            } else {
                break;
            }
        }
    }

    void pop() {
        if (cnt == 0) return;
        arr[1] = arr[cnt--];
        int i = 1;
        while (true) {
            int maxIdx = i;
            int left = i << 1;
            int right = (i << 1) | 1;

            if (left <= cnt && arr[left] > arr[maxIdx]) {
                maxIdx = left;
            }
            if (right <= cnt && arr[right] > arr[maxIdx]) {
                maxIdx = right;
            }

            if (maxIdx != i) {
                int tmp = arr[i];
                arr[i] = arr[maxIdx];
                arr[maxIdx] = tmp;
                i = maxIdx;
            } else {
                break;
            }
        }
    }

    int top() {
        if (cnt == 0) return -1;
        return arr[1];
    }

    bool empty() {
        return cnt == 0;
    }

    void remove(int x) {
        // Find and remove element x
        int pos = -1;
        for (int k = 1; k <= cnt; k++) {
            if (arr[k] == x) {
                pos = k;
                break;
            }
        }
        if (pos == -1) return;

        arr[pos] = arr[cnt--];

        // Adjust up
        int i = pos, j = pos >> 1;
        while (j > 0 && arr[j] < arr[i]) {
            int tmp = arr[i];
            arr[i] = arr[j];
            arr[j] = tmp;
            i = j;
            j >>= 1;
        }

        // Adjust down
        i = pos;
        while (true) {
            int maxIdx = i;
            int left = i << 1;
            int right = (i << 1) | 1;

            if (left <= cnt && arr[left] > arr[maxIdx]) {
                maxIdx = left;
            }
            if (right <= cnt && arr[right] > arr[maxIdx]) {
                maxIdx = right;
            }

            if (maxIdx != i) {
                int tmp = arr[i];
                arr[i] = arr[maxIdx];
                arr[maxIdx] = tmp;
                i = maxIdx;
            } else {
                break;
            }
        }
    }
};

// Min heap for floors we need to go up to
struct MinHeap {
    int arr[MAXN];
    int cnt;

    MinHeap() {
        cnt = 0;
    }

    void push(int x) {
        arr[++cnt] = x;
        int i = cnt, j = cnt >> 1;
        while (j > 0) {
            if (arr[j] > arr[i]) {
                int tmp = arr[i];
                arr[i] = arr[j];
                arr[j] = tmp;
                i = j;
                j >>= 1;
            } else {
                break;
            }
        }
    }

    void pop() {
        if (cnt == 0) return;
        arr[1] = arr[cnt--];
        int i = 1;
        while (true) {
            int minIdx = i;
            int left = i << 1;
            int right = (i << 1) | 1;

            if (left <= cnt && arr[left] < arr[minIdx]) {
                minIdx = left;
            }
            if (right <= cnt && arr[right] < arr[minIdx]) {
                minIdx = right;
            }

            if (minIdx != i) {
                int tmp = arr[i];
                arr[i] = arr[minIdx];
                arr[minIdx] = tmp;
                i = minIdx;
            } else {
                break;
            }
        }
    }

    int top() {
        if (cnt == 0) return -1;
        return arr[1];
    }

    bool empty() {
        return cnt == 0;
    }

    void remove(int x) {
        // Find and remove element x
        int pos = -1;
        for (int k = 1; k <= cnt; k++) {
            if (arr[k] == x) {
                pos = k;
                break;
            }
        }
        if (pos == -1) return;

        arr[pos] = arr[cnt--];

        // Adjust up
        int i = pos, j = pos >> 1;
        while (j > 0 && arr[j] > arr[i]) {
            int tmp = arr[i];
            arr[i] = arr[j];
            arr[j] = tmp;
            i = j;
            j >>= 1;
        }

        // Adjust down
        i = pos;
        while (true) {
            int minIdx = i;
            int left = i << 1;
            int right = (i << 1) | 1;

            if (left <= cnt && arr[left] < arr[minIdx]) {
                minIdx = left;
            }
            if (right <= cnt && arr[right] < arr[minIdx]) {
                minIdx = right;
            }

            if (minIdx != i) {
                int tmp = arr[i];
                arr[i] = arr[minIdx];
                arr[minIdx] = tmp;
                i = minIdx;
            } else {
                break;
            }
        }
    }
};

MaxHeap downHeap;  // For going down (stores actual floor numbers, max at top means closest when going down)
MinHeap upHeap;    // For going up (stores actual floor numbers, min at top means closest when going up)
int currentFloor = 0;
bool directionUp = true;

void addRequest(int floor) {
    if (floor > currentFloor) {
        upHeap.push(floor);
    } else if (floor < currentFloor) {
        downHeap.push(floor);
    }
}

void cancelRequest(int floor) {
    if (floor > currentFloor) {
        upHeap.remove(floor);
    } else if (floor < currentFloor) {
        downHeap.remove(floor);
    }
}

void action() {
    if (directionUp) {
        if (!upHeap.empty()) {
            // Go to nearest floor above
            currentFloor = upHeap.top();
            upHeap.pop();
        } else if (!downHeap.empty()) {
            // Reverse direction
            directionUp = false;
            currentFloor = downHeap.top();
            downHeap.pop();
        }
        // else: no requests, stay still
    } else {
        if (!downHeap.empty()) {
            // Go to nearest floor below
            currentFloor = downHeap.top();
            downHeap.pop();
        } else if (!upHeap.empty()) {
            // Reverse direction
            directionUp = true;
            currentFloor = upHeap.top();
            upHeap.pop();
        }
        // else: no requests, stay still
    }
}

int main() {
    int n;
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        char op[10];
        scanf("%s", op);

        if (op[0] == 'a' && op[1] == 'd') {  // add
            int x;
            scanf("%d", &x);
            addRequest(x);
        } else if (op[0] == 'c') {  // cancel
            int x;
            scanf("%d", &x);
            cancelRequest(x);
        } else if (op[0] == 'a' && op[1] == 'c') {  // action
            action();
        } else if (op[0] == 'l') {  // locate
            printf("%d\n", currentFloor);
        }
    }

    return 0;
}
