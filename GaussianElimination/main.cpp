#include<bits/stdc++.h>

struct LinearEquation{
    int n;
    int m;
    std::vector<std::vector<float>> A;
    std::vector<float> b;
};

LinearEquation inputLinearEquation(){
    int n,m;
    std::cout << "Input Rows(n): ";
    std::cin >> n;
    std::cout << "Input Columns(m): ";
    std::cin >> m;
    LinearEquation le = {n,m,std::vector<std::vector<float>>(n,std::vector<float>(m,0)),std::vector<float>(n)};
    std::cout << "Input(A) " << n << "x" << m << " Matrix\n";
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            std::cin >> le.A[i][j];
        }
    }
    std::cout << "Input Equation Values(b): \n";
    for(int i=0;i<n;i++){
        std::cin >> le.b[i];
    }
    return le;
}

void printLinearEquation(LinearEquation le){
    std::cout << "Rows(n): " << le.n << "\nColumns(m): " << le.m << "\n";
    for(int i=0;i<le.n;i++){
        for(int j=0;j<le.m;j++){
            std::cout << le.A[i][j] << "x_" << (j+1) << ((j==le.m-1)? " " : " + ");
        }
        std::cout << "= " << le.b[i] << "\n";
    }
}


bool GaussianElimination(LinearEquation &le_in, LinearEquation &le){
    if(le_in.n != le_in.m){
        return false;    
    }
    le = le_in;
    int n = le.n;
    int m = le.m;
    for(int i=0;i<n;i++){
        int k = 0;
        for(int j=0;j<m;j++){
            if(le.A[j][i]>=le.A[i][k]){
                k = j;
            }
        }
        std::swap(le.A[i],le.A[k]);
        std::swap(le.b[i],le.b[k]);
        for(int j=i+1;j<n;j++){
            float factor = le.A[j][i]/le.A[i][i];
            for(int t=i;t<n;t++){
                le.A[j][t] -= factor*le.A[i][t];
            }
            le.b[j]-=factor*le.b[i];
        }
    }
    for(int i=n-1;i>=0;i--){
        for(int j=i-1;j>=0;j--){
            float factor = le.A[j][i]/le.A[i][i];
            le.A[j][i] = 0;
            le.b[j]-=factor*le.b[i];
        }
        le.b[i]=le.b[i]/le.A[i][i];
        le.A[i][i]=1.0;
    }
    return true;
}



int main(){
    LinearEquation first = inputLinearEquation();
    printLinearEquation(first);
    LinearEquation gauss_first;
    if(GaussianElimination(first,gauss_first)){
        std::cout << "Successful\n";
        printLinearEquation(gauss_first);
    }
    else{
        std::cout << "Unsuccessful\n";
    }
    return 0;
}
