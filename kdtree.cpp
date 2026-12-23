#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <algorithm>

using namespace std;

#define N 200
#define DIM 5
#define MAX 1000

struct Node {
    int pno;
    int axis;
    Node *left;
    Node *right;
};

double p[MAX][DIM];
int order[MAX];
double q[DIM], radius;
int currentAxis;
int totalPoints = N;

double mod(double x) {
    if (x < 0)
        return -x;
    return x;
}


bool cmp(int a, int b) {
    return p[a][currentAxis] < p[b][currentAxis];
}


double distanceOfPoint(int id, int choice) {
    double dist = 0;
    double maxDist = 0;

    for (int i = 0; i < DIM; i++) {
        double d = mod(p[id][i] - q[i]);

        if (choice == 1)
            dist += d * d;
        else if (choice == 2)
            dist += d;
        else
            maxDist = max(maxDist, d);
    }

    if (choice == 1)
        return sqrt(dist);

    if (choice == 2)
        return dist;

    return maxDist;
}

// Construction of tree
Node* makeTree(int l, int r, int depth) {
    if (l > r)
        return NULL;

    int axis = depth % DIM;
    int mid = (l + r) / 2;

    currentAxis = axis;

    nth_element(order + l, order + mid,
                order + r + 1, cmp);

    Node *root = new Node;

    root->pno = order[mid];
    root->axis = axis;

    root->left = makeTree(l, mid - 1, depth + 1);
    root->right = makeTree(mid + 1, r, depth + 1);

    return root;
}

// Insert a point 
Node* insertPoint(Node *root, int id, int depth) {
    if (root == NULL) {
        Node *temp = new Node;

        temp->pno = id;
        temp->axis = depth % DIM;
        temp->left = NULL;
        temp->right = NULL;

        return temp;
    }

    int axis = root->axis;

    if (p[id][axis] < p[root->pno][axis])
        root->left = insertPoint(root->left, id, depth + 1);
    else
        root->right = insertPoint(root->right, id, depth + 1);

    return root;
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

    if (diff <= 0) {
        searchKDTree(root->left, choice, ans, cnt);

        if (mod(diff) <= radius)
            searchKDTree(root->right, choice, ans, cnt);
    }
    else {
        searchKDTree(root->right, choice, ans, cnt);

        if (mod(diff) <= radius)
            searchKDTree(root->left, choice, ans, cnt);
    }
}

// Find the nearest neighbour 
void nearestNeighbour(Node *root, int *bestId, double *bestDist) {
    if (root == NULL)
        return;

    int id = root->pno;
    int axis = root->axis;

    double dist = distanceOfPoint(id, 1);

    if (dist < *bestDist) {
        *bestDist = dist;
        *bestId = id;
    }

    double diff = q[axis] - p[id][axis];

    Node *nearSide;
    Node *farSide;

    if (diff <= 0) {
        nearSide = root->left;
        farSide = root->right;
    }
    else {
        nearSide = root->right;
        farSide = root->left;
    }

    
    nearestNeighbour(nearSide, bestId, bestDist);

   
    if (mod(diff) <= *bestDist)
        nearestNeighbour(farSide, bestId, bestDist);
}


bool insideRange(int id, double low[], double high[]) {
    for (int i = 0; i < DIM; i++) {
        if (p[id][i] < low[i] || p[id][i] > high[i])
            return false;
    }

    return true;
}

// Orthogonal range search
void orthogonalSearch(Node *root, double low[], double high[],
                      int ans[], int *cnt) {
    if (root == NULL)
        return;

    int id = root->pno;
    int axis = root->axis;

    if (insideRange(id, low, high)) {
        ans[*cnt] = id;
        (*cnt)++;
    }

    if (low[axis] <= p[id][axis])
        orthogonalSearch(root->left, low, high, ans, cnt);

    if (high[axis] >= p[id][axis])
        orthogonalSearch(root->right, low, high, ans, cnt);
}


void bruteForce(int choice, int ans[], int *cnt) {
    *cnt = 0;

    for (int i = 0; i < totalPoints; i++) {
        if (distanceOfPoint(i, choice) <= radius) {
            ans[*cnt] = i;
            (*cnt)++;
        }
    }
}

int checkSame(int kdAns[], int kdCnt, int bruteAns[], int bruteCnt) {
    if (kdCnt != bruteCnt)
        return 0;

    int a[MAX] = {0};
    int b[MAX] = {0};

    for (int i = 0; i < kdCnt; i++)
        a[kdAns[i]] = 1;

    for (int i = 0; i < bruteCnt; i++)
        b[bruteAns[i]] = 1;

    for (int i = 0; i < totalPoints; i++) {
        if (a[i] != b[i])
            return 0;
    }

    return 1;
}

// Test radius search for each distance metric
void solveForDistance(Node *root, int choice, const char name[]) {
    int kdAns[MAX], bruteAns[MAX];
    int kdCnt = 0, bruteCnt = 0;

    searchKDTree(root, choice, kdAns, &kdCnt);
    bruteForce(choice, bruteAns, &bruteCnt);

    printf("\n%s Distance\n", name);
    printf("KD Tree count = %d\n", kdCnt);
    printf("Brute force count = %d\n", bruteCnt);

    if (checkSame(kdAns, kdCnt, bruteAns, bruteCnt))
        printf("Verification: PASS\n");
    else
        printf("Verification: FAIL\n");

    for (int i = 0; i < kdCnt; i++) {
        int id = kdAns[i];

        printf("Point %d, Distance = %.4f\n",
               id, distanceOfPoint(id, choice));
    }
}


void testNearestNeighbour(Node *root) {
    int bestId = -1;
    double bestDist = 1e30;

    nearestNeighbour(root, &bestId, &bestDist);

    double bruteDist = 1e30;

    for (int i = 0; i < totalPoints; i++) {
        double dist = distanceOfPoint(i, 1);

        if (dist < bruteDist)
            bruteDist = dist;
    }

    printf("\nNearest Neighbour\n");
    printf("Point ID = %d\n", bestId);
    printf("Distance = %.4f\n", bestDist);

    if (mod(bestDist - bruteDist) < 1e-9)
        printf("Verification: PASS\n");
    else
        printf("Verification: FAIL\n");
}

// Verify orthogonal range search
void testOrthogonalRange(Node *root, double low[], double high[]) {
    int kdAns[MAX], bruteAns[MAX];
    int kdCnt = 0, bruteCnt = 0;

    orthogonalSearch(root, low, high, kdAns, &kdCnt);

    for (int i = 0; i < totalPoints; i++) {
        if (insideRange(i, low, high)) {
            bruteAns[bruteCnt] = i;
            bruteCnt++;
        }
    }

    printf("\nOrthogonal Range Search\n");
    printf("KD Tree count = %d\n", kdCnt);
    printf("Brute force count = %d\n", bruteCnt);

    if (checkSame(kdAns, kdCnt, bruteAns, bruteCnt))
        printf("Verification: PASS\n");
    else
        printf("Verification: FAIL\n");

    for (int i = 0; i < kdCnt; i++)
        printf("Point %d\n", kdAns[i]);
}


void deleteTree(Node *root) {
    if (root == NULL)
        return;

    deleteTree(root->left);
    deleteTree(root->right);

    delete root;
}

int main() {
    srand(42);

    // Generate 200 random 5D points
    for (int i = 0; i < N; i++) {
        order[i] = i;

        for (int j = 0; j < DIM; j++)
            p[i][j] = -10 + 20.0 * rand() / RAND_MAX;
    }

    Node *root = makeTree(0, N - 1, 0);

    printf("Enter query point of 5 dimensions:\n");

    for (int i = 0; i < DIM; i++)
        scanf("%lf", &q[i]);

    printf("Enter radius:\n");
    scanf("%lf", &radius);

    solveForDistance(root, 1, "Euclidean");
    solveForDistance(root, 2, "Manhattan");
    solveForDistance(root, 3, "Max Norm");

    testNearestNeighbour(root);

    double low[DIM], high[DIM];

    printf("\nEnter lower bounds of 5 dimensions:\n");

    for (int i = 0; i < DIM; i++)
        scanf("%lf", &low[i]);

    printf("Enter upper bounds of 5 dimensions:\n");

    for (int i = 0; i < DIM; i++)
        scanf("%lf", &high[i]);

    testOrthogonalRange(root, low, high);


    if (totalPoints < MAX) {
        int id = totalPoints;

        printf("\nEnter new 5D point:\n");

        for (int i = 0; i < DIM; i++)
            scanf("%lf", &p[id][i]);

        root = insertPoint(root, id, 0);
        totalPoints++;

        printf("Point %d inserted successfully.\n", id);

        printf("\nNearest neighbour after insertion:\n");
        testNearestNeighbour(root);
    }

    deleteTree(root);

    return 0;
}
