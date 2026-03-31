#include <cstdio>
#include <iostream>
using namespace std;

const int MAXN = 500005;
const int HASHSIZE = 1000003;  // Prime number for hash table

// Simple hash table for tracking deleted floors
struct HashTable {
    int keys[HASHSIZE];
    bool values[HASHSIZE];
    bool used[HASHSIZE];

    HashTable() {
        for (int i = 0; i < HASHSIZE; i++) {
            used[i] = false;
            values[i] = false;
        }
    }

    int hash(int key) {
        return ((long long)key % HASHSIZE + HASHSIZE) % HASHSIZE;
    }

    void set(int key, bool value) {
        int h = hash(key);
        while (used[h] && keys[h] != key) {
            h = (h + 1) % HASHSIZE;
        }
        keys[h] = key;
        values[h] = value;
        used[h] = true;
    }

    bool get(int key) {
        int h = hash(key);
        int start = h;
        while (used[h]) {
            if (keys[h] == key) {
                return values[h];
            }
            h = (h + 1) % HASHSIZE;
            if (h == start) break;
        }
        return false;  // Not found means not deleted
    }
};

HashTable deleted;

// Max heap for floors we need to go down to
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
        // Skip deleted elements
        while (cnt > 0 && deleted.get(arr[1])) {
            pop();
        }
        if (cnt == 0) return -1;
        return arr[1];
    }

    bool empty() {
        // Skip deleted elements
        while (cnt > 0 && deleted.get(arr[1])) {
            pop();
        }
        return cnt == 0;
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
        // Skip deleted elements
        while (cnt > 0 && deleted.get(arr[1])) {
            pop();
        }
        if (cnt == 0) return -1;
        return arr[1];
    }

    bool empty() {
        // Skip deleted elements
        while (cnt > 0 && deleted.get(arr[1])) {
            pop();
        }
        return cnt == 0;
    }
};

MaxHeap downHeap;  // For going down
MinHeap upHeap;    // For going up
int currentFloor = 0;
bool directionUp = true;

void addRequest(int floor) {
    deleted.set(floor, false);  // Mark as not deleted
    if (floor > currentFloor) {
        upHeap.push(floor);
    } else if (floor < currentFloor) {
        downHeap.push(floor);
    }
}

void cancelRequest(int floor) {
    deleted.set(floor, true);  // Lazy deletion
}

void action() {
    if (directionUp) {
        if (!upHeap.empty()) {
            // Go to nearest floor above
            currentFloor = upHeap.top();
            upHeap.pop();
            deleted.set(currentFloor, true);  // Mark as processed
        } else if (!downHeap.empty()) {
            // Reverse direction
            directionUp = false;
            currentFloor = downHeap.top();
            downHeap.pop();
            deleted.set(currentFloor, true);  // Mark as processed
        }
        // else: no requests, stay still
    } else {
        if (!downHeap.empty()) {
            // Go to nearest floor below
            currentFloor = downHeap.top();
            downHeap.pop();
            deleted.set(currentFloor, true);  // Mark as processed
        } else if (!upHeap.empty()) {
            // Reverse direction
            directionUp = true;
            currentFloor = upHeap.top();
            upHeap.pop();
            deleted.set(currentFloor, true);  // Mark as processed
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
