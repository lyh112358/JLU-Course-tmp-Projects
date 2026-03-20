#include <cstdio> //用于节约内存
using namespace std;
const int Max = 100005;
int f[Max]; // 节省了vector的动态内存管理开销
int find(int x)
{
    while (f[x] != x) // 消去递归解约内存并进行路径压缩
    {
        f[x] = f[f[x]];
        x = f[x];
    }
    return x;
}
void hb(int x, int y) // 合并x,y于一个集合中
{
    int fx = find(x), fy = find(y);
    if (fx == fy)
    {
        return;
    }
    else
    {
        f[fx] = fy;
    }
}
int main(void)
{
    int n, m;
    scanf("%d %d", &n, &m);
    for (int i = 1; i <= n; i++)
    {
        f[i] = i;
    }
    for (int i = 0; i < m; i++)
    {
        int x, y;
        scanf("%d %d", &x, &y);
        hb(x, y);
    }
    int p;
    scanf("%d", &p);
    for (int i = 0; i < p; i++)
    {
        int s, q;
        scanf("%d %d", &s, &q);
        if (find(s) == find(q)) // 若二者根相同，则在一个集合中
        {
            printf("Yes");
        }
        else
        {
            printf("No");
        }
        if (i < p - 1)
        {
            printf("\n");
        }
    }
    return 0;
} /*输入格式:
 输入由两部分组成。
 第一部分以N，M开始。N为问题涉及的元素个数，元素的编号为1,2,3,…, N。M表示等价元素对个数，1<=N,M<=100000，
 接下来M行，每行有两个元素ai和bi，表示ai和bi等价。
 第二部分以一个整数P(1<=P<=100000)开始,表示有P次询问，接下来P行，每行有两个元素ci和di，表示询问ci和di是否等价。
 输出格式:
 若干行。每行表示一个询问的结果。若ci和di等价，则输出“Yes”，否则输出“No”。*/