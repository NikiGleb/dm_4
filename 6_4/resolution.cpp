#include <iostream>
#include <limits>
#include <set>
#include <vector>

bool ReadClause(std::set<int>& clause) {
    int literal;

    while (std::cin >> literal) {
        if (literal == 0) {
            return true;
        }

        clause.insert(literal);
    }

    return false;
}

bool CheckResolution(const std::set<int>& left, const std::set<int>& right, int pivot, const std::set<int>& claimed) {
    if (pivot == 0 || pivot == std::numeric_limits<int>::min() || !left.count(pivot) || !right.count(-pivot)) {
        return false;
    }

    std::set<int> expected = left;
    expected.erase(pivot);

    for (int literal : right) {
        if (literal != -pivot) {
            expected.insert(literal);
        }
    }

    return expected == claimed;
}

int main() {
    int n, m;
    std::cin >> n >> m;

    std::vector<std::set<int>> clauses(1);
    std::vector<bool> valid(1, false);

    for (int i = 0; i < n; i++) {
        clauses.emplace_back();

        if (!ReadClause(clauses.back())) {
            std::cout << "INPUT ERROR\n";
            return 1;
        }

        valid.push_back(true);
    }

    bool all_valid = true;
    for (int i = 0; i < m; i++) {
        int left, right, pivot;
        std::set<int> claimed;

        if (!(std::cin >> left >> right >> pivot) || !ReadClause(claimed)) {
            std::cout << "INPUT ERROR\n";
            return 1;
        }

        auto current = clauses.size();
        auto valid_parent = [&](int id) { return id > 0 && static_cast<std::size_t>(id) < current && valid[id]; };
        bool ok = valid_parent(left) && valid_parent(right) && CheckResolution(clauses[left], clauses[right], pivot, claimed);

        std::cout << current << (ok ? ": OK\n" : ": ERROR\n");

        clauses.push_back(claimed);
        valid.push_back(ok);
        all_valid = all_valid && ok;
    }

    bool accepted = all_valid && clauses.size() > 1 && clauses.back().empty();
    std::cout << (accepted ? "ACCEPT\n" : "REJECT\n");

    return 0;
}
