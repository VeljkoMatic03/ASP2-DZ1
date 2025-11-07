#include <iostream>

using namespace std;

int binnum = 0, ternum = 0, binsteps = 0, tersteps = 0;

int fact(int x){
    int res = 1;
    for(int i = x; i > 0; i--){
        res *= i;
    }
    return res;
}

int binc (int n, int k){
    if( n == 0 && k != 0) return 0;
    return fact(n)/(fact(k) * fact(n-k));
}

int formula (int n, int k){
    return ((binc(n, k) + binc(n%2, k%2) * binc(n/2, k/2)) / 2);
}

int* lozanic(int n){
    int* row = new int;
    for(int i = 0; i <= n; i++){
        row[i] = formula(n, i);
    }
    return row;
}

void print(int* arr, int n){
    for(int i = 0; i <= n; i++){
        cout << arr[i] << " ";
    }
    cout << endl;
}

int binsrc (int* arr, int len, int key){
    int cnt = 0;
    cout << "Binarna pretraga" << endl;
    int low = 0, high = len, mid;
    while(low <= high){
        cnt++;
        mid = (low + high) / 2;
        cout << "low = " << low << " ; mid = " << mid << " ; high = " << high << endl;
        if(key == arr[mid]) {
            binsteps += cnt;
            binnum++;
            return mid;
        }
        else if(key < arr[mid]){
            high = mid - 1;
        }
        else low = mid + 1;
    }
    return -1;
}

int tersrc (int* arr, int len, int key){
    int cnt = 0;
    cout << "Ternarna pretraga" << endl;
    int low = 0, high = len, mid1, mid2;
    while(low <= high){
        cnt++;
        mid1 = low + (high - low) / 3;
        mid2 = high - (high - low) / 3;
        cout << "low = " << low << " ; mid1 = " << mid1 << " ; mid2 = " << mid2 << " ; high = " << high << endl;
        if(key == arr[mid1]) {
            tersteps += cnt;
            ternum ++;
            return mid1;
        }
        else if(key == arr[mid2]) {
            tersteps += cnt;
            ternum ++;
            return mid2;
        }
        else if(key < arr[mid1]) high = mid1 - 1;
        else if(key > arr[mid2] && key <= arr[high]) low = mid2 + 1;
        else{
            low = mid1 + 1;
            high = mid2 - 1;
        }
    }
    return -1;
}

int main() {
    int* arr;
    int n;
    while (1){
        cout << "----- MENI -----" << endl;
        cout << "Moguce opcije:" << endl;
        cout << "1: Unos reda Lozanicevog trougla" << endl;
        cout << "2: Unos kljuca za pretragu i pokretanje simulacije" << endl;
        cout << "3: Ispis rezultata i poredjenje performansi" << endl;
        cout << "4: Resetovanje rezulatata pretrage" << endl;
        cout << "0: Terminacija programa" << endl;
        int x;
        cout << "Izaberite opciju:";
        cin >> x;
        while (x < 0 || x > 4){
            cout << "Izaberite ispravnu opciju:";
            cin >> x;
        }
        if(x == 0) break;
        else if(x == 1){
            cout << endl << "Unesite red Lozanicevog trougla:";
            cin >> n;
            arr = lozanic(n);
            print(arr, n);
        }
        else if(x == 2){
            int key[256];
            int cnt = 0;
            cout << endl << "Unesite sekvencu kljuceva po kojima se vrsi pretraga, terminacija pokrece unos kljuca -1";
            cout << endl << "Izgled datog reda Lozanicevog trougla" << endl;
            print(arr, n);
            cin >> key[n];
            while(key[cnt++] != -1){
                binsrc(arr, n/2, key[cnt-1]) >= 0 ? cout << "Uspesna pretraga" << endl : cout << "Neuspesna pretraga" << endl;
                tersrc(arr, n/2, key[cnt-1]) >= 0 ? cout << "Uspesna pretraga" << endl : cout << "Neuspesna pretraga" << endl;
                cout << endl << "Unesite sledeci kljuc:";
                cin >> key[cnt];
            }
        }
        else if (x == 3){
            cout << "Broj uspesnih pretraga: " << binnum << endl << "Broj koraka binarne pretrage: " << binsteps << endl;
            cout << "Broj koraka ternarne pretrage: " << tersteps << endl;
            cout << "Broj koraka po uspesnoj binarnoj pretrazi: " << (float) binsteps / (float) binnum << endl;
            cout << "Broj koraka po uspesnoj ternarnoj pretrazi: " << (float) tersteps / (float) ternum << endl;
        }
        else if (x == 4){
            tersteps = 0;
            binsteps = 0;
            binnum = 0;
            ternum = 0;
        }
    }
    return 0;
}