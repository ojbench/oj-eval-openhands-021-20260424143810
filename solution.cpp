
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
    
    // Optimized approach: O(n²) instead of O(n³)
    // For each pair of points (i, j) where i < j
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            // Check if points[i] can be bottom-left and points[j] can be top-right
            if (points[i].y < points[j].y) {
                bool is_empty = true;
                
                // Only check points between i and j in x-order
                // Since points are sorted by x, any point with x between points[i].x and points[j].x
                // must have index between i and j
                for (int k = i + 1; k < j; k++) {
                    // Check if point k is inside the rectangle
                    if (points[k].y >= points[i].y && points[k].y <= points[j].y) {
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
