#include <fstream>
#include <iostream>
#include <queue>
#include <map>
#include <iomanip>
#include <chrono>
#include <algorithm>
#include <thread>

using namespace std;

const int NMax = 100000005;
const int VAL_MAX = 1000005;

int a[NMax + 5], v[NMax + 5], cnt[2 * VAL_MAX + 10];

bool eror[15];

void read(int &n, ifstream& fin){
    fin >> n;
    for(int i = 1; i <= n; ++ i){
        fin >> a[i];
    }
}

void init(int* v, int n){
    v[0] = 0;
    for(int i = 1; i <= n; ++ i){
        v[i] = a[i];
    }
}

bool check(int* v, int n){
    bool ok = 0;
    for(int i = 2; i <= n; ++ i){
        if(v[i] < v[i - 1]){
            ok = 1;
        }
    }
    return ok;
}

// void print(int* v, int n){
//     for(int i = 0; i <= n; ++ i){
//         cout << v[i] << ' ';
//     }
//     cout << '\n';
// }

void swipe(int& a, int& b){
    int x = a;
    a = b;
    b = x;
}

void selection_sort(int* v, int n){
    // // fout << setw(20) << "Selection sort: ";
    for(int i = 1; i <= n; ++ i){
        for(int j = i + 1; j <= n; ++ j){
            if(v[i] > v[j]){
                swipe(v[i], v[j]);
            }
        }
    }
    // print(v, n);
}

void insertion_sort(int* v, int n){
    // fout << setw(20) << "Insertion sort: ";
    for(int i = 2; i <= n; ++ i){
        int val = v[i];
        int key = i - 1;
        while(key > 0 && val < v[key]){
            swipe(v[key + 1], v[key]);
            -- key;
        }
        ++ key;
        v[key] = val;
    }
    // print(v, n);
}

void bubble_sort(int* v, int n){
    // fout << setw(20) << "Bubble sort: ";
    bool ok;
    int key = 1;
    do{
        ok = 1;
        for(int i = key; i < n; ++ i){
            if(v[i + 1] < v[i]){
                if(ok == 1){
                    key = i - 1;
                }
                swipe(v[i + 1], v[i]);
                ok = 0;
            }
        }
    }while(ok == 0);
    // print(v, n);
}

void heap_sort(int* v, int n){
    // fout << setw(20) << "Heap sort: ";
    priority_queue< int, vector<int>, greater<int> > q;
    for(int i = 1; i <= n; ++ i){
        q.push(v[i]);
    }
    for(int i = 1; i <= n; ++ i){
        v[i] = q.top();
        q.pop();
    }
    // print(v, n);
}

int global[NMax + 5];
void merge_sort(int* v, int st, int dr){
    if(st < dr){
        int mj = (st + dr) / 2;
        merge_sort(v, st, mj);
        merge_sort(v, mj + 1, dr);
        int i = st, j = mj + 1, pt = st;
        while(i <= mj && j <= dr){
            if(v[i] < v[j]){
                global[pt] = v[i];
                i ++;
                pt ++;
            }
            else{
                global[pt] = v[j];
                j ++;
                pt ++;
            }
        }
        while(i <= mj){
            global[pt] = v[i];
            i ++;
            pt ++;
        }
        while(j <= dr){
            global[pt] = v[j];
            j ++;
            pt ++;
        }
        for(int k = st; k <= dr; ++ k){
            v[k] = global[k];
        }
    }
}

void merge_sort_init(int* v, int n){
    // fout << setw(20) << "Merge sort: ";
    merge_sort(v, 1, n);
    // print(v, n);
}

bool counting_sort(int* v, int n){
    for(int i = 0; i < 2 * VAL_MAX; ++ i){
        cnt[i] = 0;
    }
    bool negative_flag = 0;
    for(int i = 1; i <= n; ++ i){
        if(v[i] < 0){
            negative_flag = 1;
        }
        if(v[i] < VAL_MAX && v[i] > - VAL_MAX){
            ++ cnt[v[i] + VAL_MAX];
        }
        else{
            return 1;
        }
    }
    int pt = 1;
    int i = 1;
    if(negative_flag == 0){
        i = VAL_MAX;
    }
    for(; i < 2 * VAL_MAX; ++ i){
        for(int j = 1; j <= cnt[i]; ++ j){
            v[pt] = i - VAL_MAX;
            pt ++;
        }
    }
    return 0;
}

void counting_sort_init(int* v, int n){
    // fout << setw(20) << "Counting sort: ";
    if(counting_sort(v, n) == 1){
        cout << "Error - Counting sort doesn't work with values outside of [" << - VAL_MAX << ", " << VAL_MAX << "]. ";
        // print(v, n);
    }
    else{
        // fout << "Error - Counting sort doesn't work with values outside of [" << - VAL_MAX << ", " << VAL_MAX << "]. ";
    }
}

void tree_sort(int* v, int n){
    // fout << setw(20) << "Tree sort: ";
    map<int, int> m;
    for(int i = 1; i <= n; ++ i){
            ++ m[v[i]];
    }
    int pt = 1;
    for(map<int,int>::iterator it = m.begin(); it != m.end(); ++ it){
        for(int j = 1; j <= it->second; ++ j){
            v[pt] = it->first;
            ++ pt;
        }
    }
    // print(v, n);
}

void stl_sort_init(int* v, int n){
    // fout << setw(20) << "STL sort: ";
    sort(v + 1, v + n + 1);
    // print(v, n);

}

int part(int* v, int st, int dr){
    int i = st, j = dr - 1, mj = (st + dr) / 2;
    if(v[st] < v[mj]){
        swipe(v[st], v[mj]);
    }
    if(v[st] < v[dr]){
        swipe(v[st], v[dr]);
    }
    if(v[mj] < v[dr]){
        swipe(v[dr], v[mj]);
    }
    // if(dr - st + 1 == 3){
    //     swap(v[dr], v[mj]);
    //     return mj;
    // }
    while(i <= j){
        while(v[i] <= v[dr] && i <= j){
            ++ i;
        }
        while(v[j] >= v[dr] && i <= j){
            -- j;
        }
        if(i <= j){
            swap(v[i], v[j]);
        }
    }
    swipe(v[i], v[dr]);
    return i;
}

void quick_sort(int* v, int st, int dr){
    if(st >= dr){
        return;
    }
    int pivot = part(v, st, dr);
    quick_sort(v, st, pivot - 1);
    quick_sort(v, pivot + 1, dr);
}

void quick_sort_init(int* v, int n){
    // fout << setw(20) << "Quick sort: ";
    quick_sort(v, 1, n);
    // print(v, n);
}

// void test_sorting(){
//     int n;
//     void (*test[])(int*, int) = {&selection_sort, &insertion_sort, &bubble_sort, &counting_sort_init, &tree_sort, &heap_sort, &merge_sort_init, &stl_sort_init, &quick_sort_init};
//     read(n);
//     // fout << setw(8) << "N = " << n << '\n';
//     init(v, n);
//     // // fout << setw(20) << "Unsorted array: ";
//     // // print(v, n);
//     // // fout << '\n';

//     for(int i = 0; i < 9; ++ i){
//         init(v, n);
//         auto start = chrono::high_resolution_clock::now();
//         test[i](v, n);
//         auto end = chrono::high_resolution_clock::now();
//         auto info = chrono::duration<double>(end - start);
//         // fout << '[' << info.count() << " microseconds]\n";
//         if(i != 3 && check(v, n)){
//             eror[i] = 1;
//         }
//     }
//     // fout << '\n';
// }

// void test_sorting_large(){
//     int n;
//     void (*test[])(int*, int) = {&counting_sort_init, &tree_sort, &heap_sort, &merge_sort_init, &stl_sort_init, &quick_sort_init};
//     read(n);
//     // fout << setw(8) << "N = " << n << '\n';
//     init(v, n);
//     //// fout << setw(20) << "Unsorted array: ";
//     //// print(v, n);
//     //// fout << '\n';
//     for(int i = 0; i < 6; ++ i){
//         init(v, n);
//         auto start = chrono::high_resolution_clock::now();
//         test[i](v, n);
//         auto end = chrono::high_resolution_clock::now();
//         auto info = chrono::duration<double>(end - start);
//         // fout << '[' << info.count() << " seconds]\n";
//         if(i != 0 && check(v, n)){
//             eror[i + 3] = 1;
//         }
//     }
//     // fout << '\n';
// }

// void test_sorting_pro_max(){
//     int n;
//     void (*test[])(int*, int) = {&counting_sort_init, &merge_sort_init, &stl_sort_init, &quick_sort_init};
//     read(n);
//     // fout << setw(8) << "N = " << n << '\n';
//     init(v, n);
//     for(int i = 0; i < 4; ++ i){
//         init(v, n);
//         auto start = chrono::high_resolution_clock::now();
//         test[i](v, n);
//         auto end = chrono::high_resolution_clock::now();
//         auto info = chrono::duration<double>(end - start);
//         // fout << '[' << info.count() << " seconds]\n";
//         if(i != 0 && check(v, n)){
//             eror[i + 3] = 1;
//         }
//     }
//     // fout << '\n';
// }

int main(int argc, char* argv[]){
    void (*test[])(int*, int) = {&selection_sort, &insertion_sort, &bubble_sort, &counting_sort_init, &tree_sort, &heap_sort, &merge_sort_init, &stl_sort_init, &quick_sort_init};
    ifstream fin(argv[2]);
    int n;
    read(n, fin);
    init(v, n);
    int p = argv[1][0] - '0';
    auto start = chrono::high_resolution_clock::now();
    test[p](v, n);
    auto end = chrono::high_resolution_clock::now();
    auto info = chrono::duration<double>(end - start);
    cout << info.count();
    return 0;
}
