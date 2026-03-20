#include <bits/stdc++.h>
using namespace std;
// 3x3x3 标准魔方类
class MagicCube
{
private:
    map<char, vector<vector<string>>> faces;
    map<char, string> faceNames;
    vector<vector<string>> rotateMatrixCW(const vector<vector<string>> &matrix)
    {
        int n = matrix.size();
        vector<vector<string>> result(n, vector<string>(n));
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                result[i][j] = matrix[n - 1 - j][i];
            }
        }
        return result;
    }
    void rotateCW(char face)
    {
        faces[face] = rotateMatrixCW(faces[face]);
        if (face == 'U')
        {
            vector<string> temp = faces['F'][0];
            faces['F'][0] = faces['R'][0];
            faces['R'][0] = faces['B'][0];
            faces['B'][0] = faces['L'][0];
            faces['L'][0] = temp;
        }
        else if (face == 'D')
        {
            vector<string> temp = faces['F'][2];
            faces['F'][2] = faces['L'][2];
            faces['L'][2] = faces['B'][2];
            faces['B'][2] = faces['R'][2];
            faces['R'][2] = temp;
        }
        else if (face == 'F')
        {
            vector<string> temp = faces['U'][2];
            for (int i = 0; i < 3; i++)
            {
                faces['U'][2][i] = faces['L'][2 - i][2];
            }
            for (int i = 0; i < 3; i++)
            {
                faces['L'][i][2] = faces['D'][0][i];
            }
            for (int i = 0; i < 3; i++)
            {
                faces['D'][0][i] = faces['R'][2 - i][0];
            }
            for (int i = 0; i < 3; i++)
            {
                faces['R'][i][0] = temp[i];
            }
        }
        else if (face == 'B')
        {
            vector<string> temp = faces['U'][0];
            for (int i = 0; i < 3; i++)
            {
                faces['U'][0][i] = faces['R'][i][2];
            }
            for (int i = 0; i < 3; i++)
            {
                faces['R'][i][2] = faces['D'][2][2 - i];
            }
            for (int i = 0; i < 3; i++)
            {
                faces['D'][2][i] = faces['L'][i][0];
            }
            for (int i = 0; i < 3; i++)
            {
                faces['L'][i][0] = temp[2 - i];
            }
        }
        else if (face == 'L')
        {
            vector<string> temp(3);
            for (int i = 0; i < 3; i++)
            {
                temp[i] = faces['U'][i][0];
            }
            for (int i = 0; i < 3; i++)
            {
                faces['U'][i][0] = faces['B'][2 - i][2];
            }
            for (int i = 0; i < 3; i++)
            {
                faces['B'][i][2] = faces['D'][2 - i][0];
            }
            for (int i = 0; i < 3; i++)
            {
                faces['D'][i][0] = faces['F'][i][0];
            }
            for (int i = 0; i < 3; i++)
            {
                faces['F'][i][0] = temp[i];
            }
        }
        else if (face == 'R')
        {
            vector<string> temp(3);
            for (int i = 0; i < 3; i++)
            {
                temp[i] = faces['U'][i][2];
            }
            for (int i = 0; i < 3; i++)
            {
                faces['U'][i][2] = faces['F'][i][2];
            }
            for (int i = 0; i < 3; i++)
            {
                faces['F'][i][2] = faces['D'][i][2];
            }
            for (int i = 0; i < 3; i++)
            {
                faces['D'][i][2] = faces['B'][2 - i][0];
            }
            for (int i = 0; i < 3; i++)
            {
                faces['B'][i][0] = temp[2 - i];
            }
        }
    }
    void rotateCCW(char face)
    {
        for (int i = 0; i < 3; i++)
        {
            rotateCW(face);
        }
    }

public:
    MagicCube()
    {
        faces['U'] = vector<vector<string>>(3, vector<string>(3, "白"));
        faces['D'] = vector<vector<string>>(3, vector<string>(3, "黄"));
        faces['F'] = vector<vector<string>>(3, vector<string>(3, "红"));
        faces['B'] = vector<vector<string>>(3, vector<string>(3, "粉"));
        faces['L'] = vector<vector<string>>(3, vector<string>(3, "绿"));
        faces['R'] = vector<vector<string>>(3, vector<string>(3, "蓝"));
        faceNames['U'] = "上面(U)";
        faceNames['D'] = "下面(D)";
        faceNames['F'] = "前面(F)";
        faceNames['B'] = "后面(B)";
        faceNames['L'] = "左面(L)";
        faceNames['R'] = "右面(R)";
    }
    // 显示指定面
    void displayFace(char face)
    {
        cout << "\n"
             << faceNames[face] << ":" << endl;
        for (const auto &Coulmn : faces[face])
        {
            cout << "  ";
            for (const auto &color : Coulmn)
            {
                cout << color << " ";
            }
            cout << endl;
        }
    }
    // 显示所有面
    void displayAll()
    {
        cout << "\n魔方当前状态:" << endl;

        cout << "\n  上面(U)" << endl;
        for (const auto &Coulmn : faces['U'])
        {
            cout << "  ";
            for (const auto &color : Coulmn)
            {
                cout << color << " ";
            }
            cout << endl;
        }
        cout << "\n左(L)  前(F)  右(R)  后(B)" << endl;
        for (int i = 0; i < 3; i++)
        {
            vector<char> facesOrder = {'L', 'F', 'R', 'B'};
            for (int j = 0; j < facesOrder.size(); j++)
            {
                for (const auto &color : faces[facesOrder[j]][i])
                {
                    cout << color << " ";
                }
                cout << " ";
            }
            cout << endl;
        }
        cout << "\n  下面(D)" << endl;
        for (const auto &Coulmn : faces['D'])
        {
            cout << "  ";
            for (const auto &color : Coulmn)
            {
                cout << color << " ";
            }
            cout << endl;
        }
    }
    // 旋转指定面
    void rotate(char face, bool clockwise = true)
    {
        if (clockwise)
        {
            rotateCW(face);
        }
        else
        {
            rotateCCW(face);
        }
    }
};
// NxNxN 变态魔方
class MagicCubeN
{
private:
    int n;
    map<char, vector<vector<string>>> faces;
    map<char, string> faceNames;

    vector<vector<string>> rotateMatrixCW(const vector<vector<string>> &matrix)
    {
        int size = matrix.size();
        vector<vector<string>> result(size, vector<string>(size));
        for (int i = 0; i < size; i++)
        {
            for (int j = 0; j < size; j++)
            {
                result[i][j] = matrix[size - 1 - j][i];
            }
        }
        return result;
    }
    void rotateCW(char face, int layer)
    {
        if (layer == 0)
        {
            faces[face] = rotateMatrixCW(faces[face]);
        }

        if (face == 'U')
        {
            vector<string> temp = faces['F'][layer];
            faces['F'][layer] = faces['R'][layer];
            faces['R'][layer] = faces['B'][layer];
            faces['B'][layer] = faces['L'][layer];
            faces['L'][layer] = temp;
        }
        else if (face == 'D')
        {
            vector<string> temp = faces['F'][n - 1 - layer];
            faces['F'][n - 1 - layer] = faces['L'][n - 1 - layer];
            faces['L'][n - 1 - layer] = faces['B'][n - 1 - layer];
            faces['B'][n - 1 - layer] = faces['R'][n - 1 - layer];
            faces['R'][n - 1 - layer] = temp;
        }
        else if (face == 'F')
        {
            vector<string> temp = faces['U'][n - 1 - layer];
            for (int i = 0; i < n; i++)
            {
                faces['U'][n - 1 - layer][i] = faces['L'][n - 1 - i][n - 1 - layer];
            }
            for (int i = 0; i < n; i++)
            {
                faces['L'][i][n - 1 - layer] = faces['D'][layer][i];
            }
            for (int i = 0; i < n; i++)
            {
                faces['D'][layer][i] = faces['R'][n - 1 - i][layer];
            }
            for (int i = 0; i < n; i++)
            {
                faces['R'][i][layer] = temp[i];
            }
        }
        else if (face == 'B')
        {
            vector<string> temp = faces['U'][layer];
            for (int i = 0; i < n; i++)
            {
                faces['U'][layer][i] = faces['R'][i][n - 1 - layer];
            }
            for (int i = 0; i < n; i++)
            {
                faces['R'][i][n - 1 - layer] = faces['D'][n - 1 - layer][n - 1 - i];
            }
            for (int i = 0; i < n; i++)
            {
                faces['D'][n - 1 - layer][i] = faces['L'][i][layer];
            }
            for (int i = 0; i < n; i++)
            {
                faces['L'][i][layer] = temp[n - 1 - i];
            }
        }
        else if (face == 'L')
        {
            vector<string> temp(n);
            for (int i = 0; i < n; i++)
            {
                temp[i] = faces['U'][i][layer];
            }
            for (int i = 0; i < n; i++)
            {
                faces['U'][i][layer] = faces['B'][n - 1 - i][n - 1 - layer];
            }
            for (int i = 0; i < n; i++)
            {
                faces['B'][i][n - 1 - layer] = faces['D'][n - 1 - i][layer];
            }
            for (int i = 0; i < n; i++)
            {
                faces['D'][i][layer] = faces['F'][i][layer];
            }
            for (int i = 0; i < n; i++)
            {
                faces['F'][i][layer] = temp[i];
            }
        }
        else if (face == 'R')
        {
            vector<string> temp(n);
            for (int i = 0; i < n; i++)
            {
                temp[i] = faces['U'][i][n - 1 - layer];
            }
            for (int i = 0; i < n; i++)
            {
                faces['U'][i][n - 1 - layer] = faces['F'][i][n - 1 - layer];
            }
            for (int i = 0; i < n; i++)
            {
                faces['F'][i][n - 1 - layer] = faces['D'][i][n - 1 - layer];
            }
            for (int i = 0; i < n; i++)
            {
                faces['D'][i][n - 1 - layer] = faces['B'][n - 1 - i][layer];
            }
            for (int i = 0; i < n; i++)
            {
                faces['B'][i][layer] = temp[n - 1 - i];
            }
        }
    }
    void rotateCCW(char face, int layer)
    {
        for (int i = 0; i < 3; i++)
        {
            rotateCW(face, layer);
        }
    }

public:
    MagicCubeN(int size = 3) : n(size)
    {
        faces['U'] = vector<vector<string>>(n, vector<string>(n, "白"));
        faces['D'] = vector<vector<string>>(n, vector<string>(n, "黄"));
        faces['F'] = vector<vector<string>>(n, vector<string>(n, "红"));
        faces['B'] = vector<vector<string>>(n, vector<string>(n, "粉"));
        faces['L'] = vector<vector<string>>(n, vector<string>(n, "绿"));
        faces['R'] = vector<vector<string>>(n, vector<string>(n, "蓝"));
        faceNames['U'] = "上面(U)";
        faceNames['D'] = "下面(D)";
        faceNames['F'] = "前面(F)";
        faceNames['B'] = "后面(B)";
        faceNames['L'] = "左面(L)";
        faceNames['R'] = "右面(R)";
    }
    // 显示指定面
    void displayFace(char face)
    {
        cout << "\n"
             << faceNames[face] << ":" << endl;
        for (const auto &Coulmn : faces[face])
        {
            cout << "  ";
            for (const auto &color : Coulmn)
            {
                cout << color << " ";
            }
            cout << endl;
        }
    }
    // 显示所有面
    void displayAll()
    {
        cout << "\n"
             << n << "x" << n << "x" << n << " 魔方当前状态:" << endl;
        cout << "\n上面(U)" << endl;
        for (const auto &Coulmn : faces['U'])
        {
            for (const auto &color : Coulmn)
            {
                cout << color << " ";
            }
            cout << endl;
        }
        cout << "\n左(L)  前(F)  右(R)  后(B)" << endl;
        for (int i = 0; i < n; i++)
        {
            vector<char> facesOrder = {'L', 'F', 'R', 'B'};
            for (int j = 0; j < facesOrder.size(); j++)
            {
                for (const auto &color : faces[facesOrder[j]][i])
                {
                    cout << color << " ";
                }
                cout << " ";
            }
            cout << endl;
        }
        cout << "\n下面(D)" << endl;
        for (const auto &Coulmn : faces['D'])
        {
            for (const auto &color : Coulmn)
            {
                cout << color << " ";
            }
            cout << endl;
        }
    }
    // 旋转指定面的指定层
    void rotate(char face, int layer = 0, bool clockwise = true)
    {
        if (clockwise)
        {
            rotateCW(face, layer);
        }
        else
        {
            rotateCCW(face, layer);
        }
    }
};
int main()
{
    // 测试3x3x3魔方
    MagicCube cube;
    cube.displayAll();
    cube.rotate('F', true); // 旋转前面(F)顺时针
    cube.displayAll();
    cube.rotate('R', false); // 旋转右面(R)逆时针
    cube.displayAll();
    // 测试4x4x4魔方
    MagicCubeN cube4(4);
    cube4.displayAll();
    cube4.rotate('F', 0, true); // 旋转前面(F)最外层顺时针
    cube4.displayAll();
    cube4.rotate('F', 1, true); // 旋转前面(F)第二层顺时针
    cube4.displayAll();
    return 0;
}