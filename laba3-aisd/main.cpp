#include <iostream>
#include <vector>
#include <cstddef>
#include <random>
#include <chrono>
#include <fstream>
#include <string>

struct Stats {
    size_t comparison_count = 0;
    size_t copy_count = 0;
};

class DoublyLinkedList {
private:
    struct Node {
        int data;
        Node* prev;
        Node* next;
        Node(int val) : data(val), prev(nullptr), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    size_t size_;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), size_(0) {}

    DoublyLinkedList(const std::vector<int>& values)
        : head(nullptr), tail(nullptr), size_(0) {
        for (int val : values) {
            push_back(val);
        }
    }

    ~DoublyLinkedList() {
        Node* current = head;
        while (current) {
            Node* next = current->next;
            delete current;
            current = next;
        }
    }

    void push_back(int value) {
        Node* new_node = new Node(value);
        if (!head) {
            head = tail = new_node;
        }
        else {
            tail->next = new_node;
            new_node->prev = tail;
            tail = new_node;
        }
        size_++;
    }

    std::vector<int> to_vector() const {
        std::vector<int> result;
        Node* current = head;
        while (current) {
            result.push_back(current->data);
            current = current->next;
        }
        return result;
    }

    Node* get_head() const { return head; }
    size_t size() const { return size_; }

    Node* find_min(Node* start, Stats& statistics) {
        if (!start) return nullptr;

        Node* min_node = start;
        Node* current = start->next;

        while (current) {
            statistics.comparison_count++;
            if (current->data < min_node->data) {
                min_node = current;
            }
            current = current->next;
        }

        return min_node;
    }

    void selection_sort(Stats& statistics) {
        if (!head || !head->next) return;

        Node* current = head;

        while (current) {
            Node* min_node = find_min(current, statistics);

            if (min_node != current) {
                std::swap(current->data, min_node->data);
                statistics.copy_count += 3;
            }

            current = current->next;
        }
    }
};

bool is_sorted(const std::vector<int>& arr) {
    for (size_t i = 1; i < arr.size(); i++) {
        if (arr[i - 1] > arr[i]) {
            return false;
        }
    }
    return true;
}

void generate_random_array(std::vector<int>& arr, size_t size, int seed = 0) {
    arr.resize(size);
    std::mt19937 gen(seed);
    std::uniform_int_distribution<int> dist(-10000, 10000);

    for (size_t i = 0; i < size; i++) {
        arr[i] = dist(gen);
    }
}

std::vector<int> generate_sorted_array(size_t size, bool reverse = false) {
    std::vector<int> arr(size);

    if (reverse) {
        for (size_t i = 0; i < size; i++) {
            arr[i] = static_cast<int>(size - i);
        }
    }
    else {
        for (size_t i = 0; i < size; i++) {
            arr[i] = static_cast<int>(i + 1);
        }
    }

    return arr;
}

Stats selection_sort_list(std::vector<int>& arr) {
    Stats statistics;

    DoublyLinkedList list(arr);

    list.selection_sort(statistics);

    std::vector<int> sorted = list.to_vector();

    for (size_t i = 0; i < arr.size(); i++) {
        arr[i] = sorted[i];
        statistics.copy_count++;
    }

    return statistics;
}

Stats shell_sort(std::vector<int>& arr) {
    Stats statistics;

    std::vector<size_t> gaps = { 701, 301, 132, 57, 23, 10, 4, 1 };

    for (size_t gap : gaps) {
        if (gap >= arr.size()) continue;

        for (size_t i = gap; i < arr.size(); i++) {
            int temp = arr[i];
            statistics.copy_count++;

          
                size_t j;
            for (j = i; j >= gap; j -= gap) {
                statistics.comparison_count++;
                if (arr[j - gap] <= temp) {
                    break;
                }
                arr[j] = arr[j - gap];
                statistics.copy_count++;
            }

            if (j != i) {
                arr[j] = temp;
                statistics.copy_count++;
            }
        }
    }

    return statistics;
}

Stats natural_two_way_merge_sort(std::vector<int>& arr) {
    Stats statistics;

    if (arr.size() <= 1) {
        return statistics;
    }

    std::vector<int> temp(arr.size());
    bool from_a_to_b = true;

    while (true) {
        size_t i = 0;
        size_t series_count = 0;

        while (i < arr.size()) {
            size_t j = i + 1;
            while (j < arr.size()) {
                statistics.comparison_count++;
                if (arr[j - 1] > arr[j]) {
                    break;
                }
                j++;
            }

            if (from_a_to_b) {
                for (size_t k = i; k < j; k++) {
                    temp[k] = arr[k];
                    statistics.copy_count++;
                }
            }

            series_count++;
            i = j;
        }

        if (series_count <= 1) {
            if (!from_a_to_b) {
                for (size_t k = 0; k < arr.size(); k++) {
                    arr[k] = temp[k];
                    statistics.copy_count++;
                }
            }
            break;
        }

        size_t pos = 0;
        i = 0;

        while (i < arr.size()) {
            size_t end1 = i + 1;
            while (end1 < arr.size()) {
                statistics.comparison_count++;
                if (arr[end1 - 1] > arr[end1]) {
                    break;
                }
                end1++;
            }

            if (end1 >= arr.size()) {
                if (from_a_to_b) {
                    for (size_t k = i; k < end1; k++) {
                        temp[pos++] = arr[k];
                        statistics.copy_count++;
                    }
                }
                else {
                    for (size_t k = i; k < end1; k++) {
                        arr[pos++] = temp[k];
                        statistics.copy_count++;
                    }
                }
                break;
            }

            size_t end2 = end1 + 1;
            while (end2 < arr.size()) {
                statistics.comparison_count++;
                if (arr[end2 - 1] > arr[end2]) {
                    break;
                }
                end2++;
            }

            size_t p1 = i, p2 = end1;

            while (p1 < end1 && p2 < end2) {
                statistics.comparison_count++;
                if (from_a_to_b) {
                    if (arr[p1] <= arr[p2]) {
                        temp[pos++] = arr[p1++];
                    }
                    else {
                        temp[pos++] = arr[p2++];
                    }
                }
                else {
                    if (temp[p1] <= temp[p2]) {
                        arr[pos++] = temp[p1++];
                    }
                    else {
                        arr[pos++] = temp[p2++];
                    }
                }
                statistics.copy_count++;
            }

            while (p1 < end1) {
                if (from_a_to_b) {
                    temp[pos++] = arr[p1++];
                }
                else {
                    arr[pos++] = temp[p1++];
                }
                statistics.copy_count++;
            }

            while (p2 < end2) {
                if (from_a_to_b) {
                    temp[pos++] = arr[p2++];
                }
                else {
                    arr[pos++] = temp[p2++];
                }
                statistics.copy_count++;
            }

            i = end2;
        }

        from_a_to_b = !from_a_to_b;
    }

    return statistics;
}


struct ExperimentResult {
    size_t size;
    Stats average_random;
    Stats best_case;
    Stats worst_case;
    double time_random;
    double time_best;
    double time_worst;
};

void run_experiments_for_algorithm(
    const std::string& algorithm_name,
    Stats(*sort_func)(std::vector<int>&),
    const std::vector<size_t>& sizes,
    const std::string& output_filename
) {
    std::cout << "Running experiments for " << algorithm_name << "..." << std::endl;

    std::ofstream output_file(output_filename);
    output_file << "Size,Avg_Comparisons,Avg_Copies,Best_Comparisons,Best_Copies,Worst_Comparisons,Worst_Copies,"
        << "Avg_Time(ms),Best_Time(ms),Worst_Time(ms)\n";

    for (size_t size : sizes) {
        std::cout << "  Testing size: " << size << std::endl;

        ExperimentResult result;
        result.size = size;

        Stats total_random;
        double total_time_random = 0.0;
        const int num_trials = 100;

        for (int trial = 0; trial < num_trials; trial++) {
            std::vector<int> arr;
            generate_random_array(arr, size, trial);

            auto start = std::chrono::high_resolution_clock::now();
            Stats stats = sort_func(arr);
            auto end = std::chrono::high_resolution_clock::now();

            total_random.comparison_count += stats.comparison_count;
            total_random.copy_count += stats.copy_count;
            total_time_random += std::chrono::duration<double, std::milli>(end - start).count();

            if (!is_sorted(arr)) {
                std::cerr << "ERROR: Array not sorted correctly in " << algorithm_name << "!" << std::endl;
            }
        }

        result.average_random.comparison_count = total_random.comparison_count / num_trials;
        result.average_random.copy_count = total_random.copy_count / num_trials;
        result.time_random = total_time_random / num_trials;

        std::vector<int> best_case_arr = generate_sorted_array(size, false);

        auto start = std::chrono::high_resolution_clock::now();
        result.best_case = sort_func(best_case_arr);
        auto end = std::chrono::high_resolution_clock::now();
        result.time_best = std::chrono::duration<double, std::milli>(end - start).count();

        if (!is_sorted(best_case_arr)) {
            std::cerr << "ERROR: Best case array not sorted correctly in " << algorithm_name << "!" << std::endl;
        }

        std::vector<int> worst_case_arr = generate_sorted_array(size, true);

        start = std::chrono::high_resolution_clock::now();
        result.worst_case = sort_func(worst_case_arr);
        end = std::chrono::high_resolution_clock::now();
        result.time_worst = std::chrono::duration<double, std::milli>(end - start).count();

        if (!is_sorted(worst_case_arr)) {
            std::cerr << "ERROR: Worst case array not sorted correctly in " << algorithm_name << "!" << std::endl;
        }

        output_file << size << ","
            << result.average_random.comparison_count << ","
            << result.average_random.copy_count << ","
            << result.best_case.comparison_count << ","
            << result.best_case.copy_count << ","
            << result.worst_case.comparison_count << ","
            << result.worst_case.copy_count << ","
            << result.time_random << ","
            << result.time_best << ","
            << result.time_worst << "\n";
    }

    output_file.close();
    std::cout << "Results saved to " << output_filename << std::endl;
}

int main() {
    std::vector<size_t> sizes = { 100, 200, 300, 400, 500, 600, 700, 800, 900, 1000 };

    std::cout << "=== Starting Sorting Algorithms Experiments ===" << std::endl;
    std::cout << "Array sizes: ";
    for (size_t size : sizes) {
        std::cout << size << " ";
    }
    std::cout << std::endl << std::endl;

    run_experiments_for_algorithm(
        "Selection Sort (with list)",
        selection_sort_list,
        sizes,
        "selection_sort_results.csv"
    );

        run_experiments_for_algorithm(
            "Shell Sort",
            shell_sort,
            sizes,
            "shell_sort_results.csv"
        );

    run_experiments_for_algorithm(
        "Natural Two-Way Merge Sort",
        natural_two_way_merge_sort,
        sizes,
        "merge_sort_results.csv"
    );

    std::cout << "\n=== All experiments completed successfully! ===" << std::endl;
    std::cout << "CSV files have been created:" << std::endl;
    std::cout << "  - selection_sort_results.csv" << std::endl;
    std::cout << "  - shell_sort_results.csv" << std::endl;
    std::cout << "  - merge_sort_results.csv" << std::endl;
    std::cout << "\nUse Python script to create graphs and analyze results." << std::endl;

    std::cout << "\n=== Theoretical Complexities ===" << std::endl;
    std::cout << "1. Selection Sort:" << std::endl;
    std::cout << "   - Time complexity: O(n²) in all cases" << std::endl;
    std::cout << "   - Space complexity: O(1)" << std::endl;

    std::cout << "\n2. Shell Sort:" << std::endl;
    std::cout << "   - Time complexity: O(n log² n) average, depends on gap sequence" << std::endl;
    std::cout << "   - Best case (already sorted): O(n log n)" << std::endl;
    std::cout << "   - Worst case: O(n²) with poor gap sequence" << std::endl;
    std::cout << "   - Space complexity: O(1)" << std::endl;

    std::cout << "\n3. Natural Two-Way Merge Sort:" << std::endl;
    std::cout << "   - Time complexity: O(n log n) average and worst case" << std::endl;
    std::cout << "   - Best case (already sorted): O(n)" << std::endl;
    std::cout << "   - Space complexity: O(n)" << std::endl;

    return 0;
}