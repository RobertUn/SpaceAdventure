//
// Created by unrob on 10.09.2026.
//

#ifndef SPACE_ADVENTURE_RECORDINTERFACE_H
#define SPACE_ADVENTURE_RECORDINTERFACE_H

#include <iostream>
#include <fstream>
#include <vector>
#include <array>
#include <algorithm>

class RecordInterface {
private:
    const std::string file_path = "../data/records.bin";
    std::array<double, 5> records_data{};

    RecordInterface() {
        load_records();
    }
    ~RecordInterface() = default;

    RecordInterface(const RecordInterface&) = delete;
    RecordInterface& operator=(const RecordInterface&) = delete;

public:
    static RecordInterface& get_instance() {
        static RecordInterface instance;
        return instance;
    }

    void load_records() {
        std::ifstream data(file_path, std::ios::binary);
        if (!data) return;
        data.read(reinterpret_cast<char*>(records_data.data()), sizeof(records_data[0]) * records_data.size());
    }

    void update_records(double new_record) {
        // предпологается, что данные расположенны по убыванию
        // for (size_t i = 0; i < records_data.size(); i++) {
        //     if (records_data[i] < new_record) {
        //         for (size_t j = records_data.size() - i - 1; j > i; j--) {
        //             records_data[j] = records_data[j + 1];
        //         }
        //         records_data[i] = new_record;
        //     }
        // }
        auto it = std::lower_bound(records_data.begin(), records_data.end(), new_record, std::greater<double>());
        if (it != records_data.end()) {
            std::cout << *it << std::endl;
            std::move_backward(it, records_data.end() - 1, records_data.end());
            *it = new_record;

            std::ofstream data(file_path, std::ios::binary);
            if (!data) return;
            data.write(reinterpret_cast<char*>(records_data.data()), sizeof(records_data[0]) * records_data.size());
        }
    }

    double get_record(size_t index) const {
        return records_data[index];
    }
};


#endif //SPACE_ADVENTURE_RECORDINTERFACE_H