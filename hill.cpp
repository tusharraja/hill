#include <bits/stdc++.h>
using namespace std;

static inline int mod26(int x)
{
  x %= 26;
  if (x < 0)
    x += 26;
  return x;
}

vector<vector<int>> keyMatrix3x3(3, vector<int>(3));

int modInverse(int a, int m = 26)
{
  a = mod26(a);
  for (int x = 1; x < m; x++)
    if ((a * x) % m == 1)
      return x;
  return -1;
}

int minorDet2x2(const vector<vector<int>> &M, int r, int c)
{
  int rr[2], cc[2], ri = 0, ci = 0;
  for (int i = 0; i < 3; i++)
    if (i != r)
      rr[ri++] = i;
  for (int j = 0; j < 3; j++)
    if (j != c)
      cc[ci++] = j;
  int a = M[rr[0]][cc[0]], b = M[rr[0]][cc[1]];
  int c2 = M[rr[1]][cc[0]], d = M[rr[1]][cc[1]];
  return a * d - b * c2;
}

vector<vector<int>> adjoint3x3(const vector<vector<int>> &M)
{
  // Cofactor matrix
  vector<vector<int>> cof(3, vector<int>(3));
  for (int i = 0; i < 3; i++)
  {
    for (int j = 0; j < 3; j++)
    {
      int sign = ((i + j) % 2 == 0) ? 1 : -1;
      cof[i][j] = sign * minorDet2x2(M, i, j);
    }
  }
  // Adjoint
  vector<vector<int>> adj(3, vector<int>(3));
  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++)
      adj[i][j] = mod26(cof[j][i]);
  return adj;
}

int determinant3x3_raw(const vector<vector<int>> &M)
{
  // determinant
  int det =
      M[0][0] * (M[1][1] * M[2][2] - M[1][2] * M[2][1]) -
      M[0][1] * (M[1][0] * M[2][2] - M[1][2] * M[2][0]) +
      M[0][2] * (M[1][0] * M[2][1] - M[1][1] * M[2][0]);
  return det;
}

vector<vector<int>> inverseMatrix3x3(const vector<vector<int>> &M)
{
  int det = mod26(determinant3x3_raw(M));
  int invDet = modInverse(det, 26);
  if (invDet == -1)
  {
    cout << "Matrix not invertible mod 26 (det=" << det << ")\n";
    exit(0);
  }
  vector<vector<int>> adj = adjoint3x3(M);
  vector<vector<int>> inv(3, vector<int>(3));
  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++)
      inv[i][j] = mod26(adj[i][j] * invDet);
  return inv;
}

void setHillKey3x3()
{
  cout << "Enter 9-letter uppercase key (for 3x3 matrix): ";
  string key;
  cin >> key;
  if (key.size() != 9)
  {
    cout << "Key must be exactly 9 letters!\n";
    exit(0);
  }
  for (char ch : key)
  {
    if (!(ch >= 'A' && ch <= 'Z'))
    {
      cout << "Key must be UPPERCASE letters only!\n";
      exit(0);
    }
  }
  int k = 0;
  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++)
      keyMatrix3x3[i][j] = key[k++] - 'A';
}

static void printVec(const vector<int> &v)
{
  cout << '[';
  for (int i = 0; i < (int)v.size(); ++i)
    cout << v[i] << (i + 1 == (int)v.size() ? "" : " ");
  cout << "]";
}

static void printMat(const vector<vector<int>> &M)
{
  for (int r = 0; r < 3; r++)
  {
    cout << '[';
    for (int c = 0; c < 3; c++)
      cout << M[r][c] << (c == 2 ? "" : " ");
    cout << "]\n";
  }
}

string hillEncrypt3x3(string text)
{
  for (char &c : text)
    c = toupper(c);
  while (text.size() % 3)
    text += 'X';

  string result;
  for (size_t i = 0; i < text.size(); i += 3)
  {
    vector<int> P(3);
    for (int j = 0; j < 3; j++)
      P[j] = text[i + j] - 'A';

    // C = K * P
    vector<int> C(3, 0);
    for (int r = 0; r < 3; r++)
    {
      for (int c = 0; c < 3; c++)
        C[r] += keyMatrix3x3[r][c] * P[c];
      C[r] = mod26(C[r]);
    }

    cout << "\nP * K mod 26:\n";
    printVec(P);
    cout << " * \n";
    printMat(keyMatrix3x3);
    cout << "= ";
    printVec(C);
    cout << " mod 26\n";

    for (int val : C)
      result += char(val + 'A');
  }
  return result;
}

string hillDecrypt3x3(string text)
{
  for (char &c : text)
    c = toupper(c);
  while (text.size() % 3)
    text += 'X';

  vector<vector<int>> invK = inverseMatrix3x3(keyMatrix3x3);

  cout << "\nInverse Key Matrix (mod 26):\n";
  printMat(invK);

  string result;
  for (size_t i = 0; i < text.size(); i += 3)
  {
    vector<int> C(3);
    for (int j = 0; j < 3; j++)
      C[j] = text[i + j] - 'A';

    // P = K^{-1} * C
    vector<int> P(3, 0);
    for (int r = 0; r < 3; r++)
    {
      for (int c = 0; c < 3; c++)
        P[r] += invK[r][c] * C[c];
      P[r] = mod26(P[r]);
    }

    cout << "\nC * K^-1 mod 26:\n";
    printVec(C);
    cout << " * \n";
    printMat(invK);
    cout << "= ";
    printVec(P);
    cout << " mod 26\n";

    for (int val : P)
      result += char(val + 'A');
  }
  return result;
}

int main()
{
  while (true)
  {
    cout << "\n HILL CIPHER (3x3) \n";
    cout << "1. Encrypt\n";
    cout << "2. Decrypt\n";
    cout << "3. Quit\n";
    cout << "Enter choice: ";

    int choice;
    if (!(cin >> choice))
      return 0;
    cin.ignore();

    if (choice == 3)
      break;

    setHillKey3x3();
    cin.ignore();

    string text;
    cout << "Enter text: ";
    getline(cin, text);

    if (choice == 1)
    {
      string enc = hillEncrypt3x3(text);
      cout << "Ciphertext: " << enc << "\n";
    }
    else if (choice == 2)
    {
      string dec = hillDecrypt3x3(text);
      cout << "Decrypted: " << dec << "\n";
    }
    else
    {
      cout << "Invalid choice!\n";
    }
  }
  return 0;
}
