#include <iostream>
#include <vector>
#include <cmath>
#include <limits>
using namespace std;

void gaussSeidel(const vector<vector<double>>& A, const vector<double>& b, 
    vector<double>& x, double tol, int maxIter) {

    int n = A.size();

    for (int iter = 0; iter < maxIter; iter++) {
        vector<double> x_old = x;
        for (int i = 0; i < n; i++) {
            double sum = 0.0;   
            for (int j = 0; j < n; j++) {
                if (j != i) {
                    sum += A[i][j] * x[j];
                }
            }
            x[i] = (b[i] - sum) / A[i][i];
        }

        // Check for convergence
        double error = 0.0;
        for (int i = 0; i < n; i++) {
            error += pow(x[i] - x_old[i], 2);
        }
        error = sqrt(error);
        if (error < tol) {
            cout << "Converged in " << iter + 1 << " iterations." << endl;
            return;
        }
    }
    cout << "Did not converge within the maximum number of iterations." << endl;
}

int main() {
    int n;
    cout << "Enter size of matrix: ";
    cin >> n;

    vector<vector<double>> A(n, vector<double>(n));
    vector<double> b(n);
    vector<double> x(n, 0); // initial guess = 0

    // 🔹 input matriks A
    cout << "Enter matrix A:\n";
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            cin >> A[i][j];
        }
    }

    // 🔹 input vektor b
    cout << "Enter vector b:\n";
    for(int i = 0; i < n; i++){
        cin >> b[i];
    }

    // jalankan Gauss-Seidel
    gaussSeidel(A, b, x, 0.001, 100);

    // output hasil
    cout << "Solution:\n";
    for(int i = 0; i < n; i++){
        cout << "x[" << i << "] = " << x[i] << endl;
    }

    return 0;
}
