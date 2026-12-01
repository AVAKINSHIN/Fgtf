#define _USE_MATH_DEFINES
#include <cmath>
#include <chrono>
#include <fstream>
#include <iostream>
#include <locale>
#include <random>
#include <string>
#include <vector>
#include <queue>
using namespace std;
mt19937 mt(chrono::steady_clock::now().time_since_epoch().count());
uniform_real_distribution<>U(0., 1.);

struct Point {
    double x;
    double y;
    static Point random() { return { U(mt), U(mt) }; }
};

vector<vector<size_t>> graph;

bool buildGraph(const vector<Point>& pts, double r) 
{
    size_t n = pts.size();
    graph.resize(n);
    for (auto& i : graph) i.resize(0);
    r = r * r;
    size_t index = -1;
    for (size_t d{}; d < n; d++) 
    {
        for (size_t t{ d + 1 }; t < n; t++) 
        {
            double dx = pts[d].x - pts[t].x;
            double dy = pts[d].y - pts[t].y;
            if (dx * dx + dy * dy > r) continue;
            if (index == d) 
            {
                graph[d].push_back(t);
                graph[t].push_back(d);
            }
            else if (index == -1 || graph[index].size() == 1) 
            {
                index = d;
                graph[d].push_back(t);
                graph[t].push_back(d);
            }
            else { return false; }
        }
    }
    if (index == -1) return false;
    return graph[index].size() == n - 1;
}

bool isStar(const vector<Point>& pts, double r) 
{
    size_t n = pts.size();
    if (n <= 1) return true;
    return buildGraph(pts, r);
}

double estimatePconn(size_t n, double r, size_t trials) 
{
    size_t ok = 0;
    vector<Point> pts(n);
    for (size_t t = 0; t < trials; t++) 
    {
        for (size_t d = 0; d < n; d++) pts[d] = Point::random();
        if (isStar(pts, r)) ++ok;
    }
    return (double)ok / trials;
}

int main() 
{
    size_t trials = 10'000'000;
    auto save = [trials](ostream& out) 
    {
        constexpr size_t n_start = 1;
        constexpr size_t n_end = 7;
        auto rlist = { 0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9 };
        out.imbue(locale("ru_RU.UTF-8"));
        out << "r";
        for (size_t n{ n_start }; n <= n_end; ++n) {
            out << ";n=" << n;
        }
        for (auto r : rlist) {
            out << "\n" << r;
            for (size_t n{ n_start }; n <= n_end; ++n) {
                double p = estimatePconn(n, r, trials);
                out << ";" << p;
            }
        }
        out << "\n";
    };
    ofstream out{ "out.csv" };
    save(out);
    return 0;
}
