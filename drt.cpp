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
std::mt19937 mt(std::chrono::steady_clock::now().time_since_epoch().count());
std::uniform_real_distribution<>U(0., 1.);

struct Point {
    double x;
    double y;
    static Point random(double R1, double R2) 
    {
        double rho = sqrt(R1 * R1 + U(mt) * (R2 * R2 - R1 * R1));
        double th = 2.0 * M_PI * U(mt);
        return { rho * cos(th), rho * sin(th) };
    }
    void print() const { cout << "(x=" << x << "; y=" << y << ")\n"; }
};

vector<vector<size_t>> buildGraph(const vector<Point>& pts, double r) 
{
    size_t n = pts.size();
    vector<vector<size_t>> graph(n);
    r = r * r;
    for (size_t d{}; d < n; d++) 
    {
        for (size_t t{ d + 1 }; t < n; t++) 
        {
            double dx = pts[d].x - pts[t].x;
            double dy = pts[d].y - pts[t].y;
            if (dx * dx + dy * dy > r) continue;
            graph[d].push_back(t);
            graph[t].push_back(d);
        }
    }
    return graph;
}

bool isConnected(const vector<Point>& pts, double r) 
{
    auto graph = buildGraph(pts, r);
    size_t n = graph.size();
    if (n <= 1) return true;
    vector<bool> visited(n, false);
    queue<size_t> q; q.push(0); visited[0] = true;
    size_t cnt = 1;
    while (!q.empty()) 
    {
        size_t u = q.front(); q.pop();
        for (size_t v : graph[u]) if (!visited[v]) 
        { visited[v] = true; ++cnt; q.push(v); }
    }
    return cnt == n;
}

double estimatePconn(size_t n, double R1, double R2, double r, size_t trials) 
{
    size_t ok = 0;
    vector<Point> pts(n);
    for (size_t t = 0; t < trials; t++) 
    {
        for (size_t d = 0; d < n; d++) pts[d] = Point::random(R1, R2);
        if (isConnected(pts, r)) ok++;
    }
    return (double)ok / trials;
}

int main() 
{
    double R2 = 10.;
    size_t trials = 10'000;
    auto save = [trials](double R1, double R2, std::ostream& out) 
    {
        out.imbue(locale("ru_RU.UTF-8"));
        auto rlist = { 3., 4., 5., 6., 7. };
        out << "n";
        for (auto r : rlist) { out << ";r=" << r; }
        out << '\n';
        for (size_t n{ 5 }; n <= 30; ++n) 
        {
            out << n;
            for (auto r : rlist)
            {
                double p = estimatePconn(n, R1, R2, r, trials);
                out << ";" << p;
            }
            out << '\n';
        }
    };
    for (auto R1 : { 0., 2., 5., 7., 9.9 }) 
    {
        ofstream out("R1kR2=" + to_string(R1 / R2) + ".csv");
        save(R1, R2, out);
    }
    return 0;
}
