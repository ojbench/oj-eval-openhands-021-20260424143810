
#include <iostream>
#include <vector>
#include <algorithm>
#include <set>

using namespace std;

struct Point {
    long long x, y;
    Point(long long x_, long long y_) : x(x_), y(y_) {}
    
    bool operator<(const Point& other) const {
        if (x != other.x) return x < other.x;
        return y < other.y;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int n;
    cin >> n;
    
    vector<Point> points;
    for (int i = 0; i < n; i++) {
        long long x, y;
        cin >> x >> y;
        points.emplace_back(x, y);
    }
    
    // Sort points by x-coordinate
    sort(points.begin(), points.end(), [](const Point& a, const Point& b) {
        return a.x < b.x;
    });
    
    // Create a set of all points for quick lookup
    set<Point> point_set(points.begin(), points.end());
    
    long long count = 0;
    
    // For each pair of points (i, j) where i < j
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            // Check if points[i] can be bottom-left and points[j] can be top-right
            if (points[i].y < points[j].y) {
                bool is_empty = true;
                
                // Check if there are any points inside the rectangle
                // Rectangle boundaries: x in [points[i].x, points[j].x], y in [points[i].y, points[j].y]
                for (int k = 0; k < n; k++) {
                    if (k == i || k == j) continue;
                    
                    // Check if point k is inside or on the boundary of the rectangle
                    if (points[k].x >= points[i].x && points[k].x <= points[j].x &&
                        points[k].y >= points[i].y && points[k].y <= points[j].y) {
                        is_empty = false;
                        break;
                    }
                }
                
                if (is_empty) {
                    count++;
                }
            }
        }
    }
    
    cout << count << endl;
    
    return 0;
}
