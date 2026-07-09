#include <cstdio>
#include <cstdlib>
#include <cmath>

#define N 200
#define DIM 5

struct Node {
    int pno;
    int axis;
    Node *left;
    Node *right;
};

double p[N][DIM];
int order[N];
double q[DIM], radius;
int currentAxis;

double mod(double x) {
    if (x < 0)
        return -x;
    return x;
}

int cmp(const void *a, const void *b) {
    int x = *(int *)a;
    int y = *(int *)b;

    if (p[x][currentAxis] < p[y][currentAxis])
        return -1;
    if (p[x][currentAxis] > p[y][currentAxis])
        return 1;
    return 0;
}

double distanceOfPoint(int id, int choice) {
    double ans = 0;
    double maxValue = 0;

    for (int i = 0; i < DIM; i++) {
        double d = mod(p[id][i] - q[i]);

        if (choice == 1) {
            ans += d * d;          // Euclidean
        } else if (choice == 2) {
            ans += d;              // Manhattan
        } else {
            if (d > maxValue)
                maxValue = d;      // Max norm
        }
    }

    if (choice == 1)
        return sqrt(ans);
    if (choice == 2)
        return ans;
    return maxValue;
}

Node* makeTree(int l, int r, int depth) {
    if (l > r)
        return NULL;

    int axis = depth % DIM;
    int mid = (l + r) / 2;

    currentAxis = axis;
    qsort(order + l, r - l + 1, sizeof(int), cmp);

    Node *temp = new Node;
    temp->pno = order[mid];
    temp->axis = axis;
    temp->left = makeTree(l, mid - 1, depth + 1);
    temp->right = makeTree(mid + 1, r, depth + 1);

    return temp;
}

void searchKDTree(Node *root, int choice, int ans[], int *cnt) {
    if (root == NULL)
        return;

    int id = root->pno;
    int axis = root->axis;
    double diff = q[axis] - p[id][axis];

    if (distanceOfPoint(id, choice) <= radius) {
        ans[*cnt] = id;
        (*cnt)++;
    }

    // First go to the side where the query point lies.
    // Go to the other side only if the radius crosses the splitting line.
    if (diff <= 0) {
        searchKDTree(root->left, choice, ans, cnt);

        if (mod(diff) <= radius)
            searchKDTree(root->right, choice, ans, cnt);
    } else {
        searchKDTree(root->right, choice, ans, cnt);

        if (mod(diff) <= radius)
            searchKDTree(root->left, choice, ans, cnt);
    }
}

void bruteForce(int choice, int ans[], int *cnt) {
    *cnt = 0;

    for (int i = 0; i < N; i++) {
        if (distanceOfPoint(i, choice) <= radius) {
            ans[*cnt] = i;
            (*cnt)++;
        }
    }
}

int checkSame(int kdAns[], int kdCnt, int bruteAns[], int bruteCnt) {
    int a[N] = {0};
    int b[N] = {0};

    if (kdCnt != bruteCnt)
        return 0;

    for (int i = 0; i < kdCnt; i++)
        a[kdAns[i]] = 1;

    for (int i = 0; i < bruteCnt; i++)
        b[bruteAns[i]] = 1;

    for (int i = 0; i < N; i++) {
        if (a[i] != b[i])
            return 0;
    }

    return 1;
}

void solveForDistance(Node *root, int choice, const char name[]) {
    int kdAns[N], bruteAns[N];
    int kdCnt = 0, bruteCnt = 0;

    searchKDTree(root, choice, kdAns, &kdCnt);
    bruteForce(choice, bruteAns, &bruteCnt);

    printf("\n%s Distance\n", name);
    printf("KD Tree answer count = %d\n", kdCnt);
    printf("Brute force count    = %d\n", bruteCnt);

    if (checkSame(kdAns, kdCnt, bruteAns, bruteCnt))
        printf("Verification: PASS\n");
    else
        printf("Verification: FAIL\n");

    printf("Points found by KD Tree:\n");
    for (int i = 0; i < kdCnt; i++) {
        int id = kdAns[i];
        printf("Point %d, distance = %.4f\n", id, distanceOfPoint(id, choice));
    }
}

int main() {
    srand(42);

    for (int i = 0; i < N; i++) {
        order[i] = i;

        for (int j = 0; j < DIM; j++) {
            p[i][j] = -10 + 20 * ((double)rand() / RAND_MAX);
        }
    }

    printf("Enter query point of 5 dimensions:\n");
    for (int i = 0; i < DIM; i++)
        scanf("%lf", &q[i]);

    printf("Enter radius: ");
    scanf("%lf", &radius);

    Node *root = makeTree(0, N - 1, 0);

    solveForDistance(root, 1, "Euclidean");
    solveForDistance(root, 2, "Manhattan");
    solveForDistance(root, 3, "Max Norm");

    printf("\nThe same KD Tree method works for Manhattan and Max Norm also.\n");
    printf("Only the distance formula changes. The answers were checked with brute force.\n");

    return 0;
}
