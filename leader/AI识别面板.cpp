#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

bool compareLights(const vector<int>& light1, const vector<int>& light2) {
    return light1[2] < light2[2];
}

vector<int> sort_lights(int N, vector<vector<int>>& lights) {
    // 首先根据灯的y1坐标（顶部）对灯进行排序，确保从顶部到底部排序
    sort(lights.begin(), lights.end(), compareLights);

    vector<int> sorted_lights;  // 排序后的灯编号列表
    while (!lights.empty()) {
        // 选择最高的灯（列表中的第一个灯）作为基准灯
        vector<int> base_light = lights[0];
        lights.erase(lights.begin());
        vector<vector<int>> row_lights;  // 初始化当前行的灯列表，包括基准灯
        row_lights.push_back(base_light);

        // 计算灯的半径，因为灯的大小都是相同的，所以半径是固定值
        double radius = (base_light[4] - base_light[2]) / 2.0;

        // 在剩余的灯中找出属于同一行的灯
        vector<vector<int>> remaining_lights;
        for (vector<int>& light : lights) {
            if (abs(light[2] - base_light[2]) <= radius) {  // 同一行的条件
                row_lights.push_back(light);
            } else {
                remaining_lights.push_back(light);
            }
        }

        // 对同一行的灯按照x1坐标（从左到右）排序
        sort(row_lights.begin(), row_lights.end(), [](const vector<int>& light1, const vector<int>& light2) {
            return light1[1] < light2[1];
        });

        // 将当前行的灯编号加入到排序列表中
        for (const vector<int>& light : row_lights) {
            sorted_lights.push_back(light[0]);
        }

        // 更新剩余的灯列表
        lights = remaining_lights;
    }

    return sorted_lights;
}

int main() {
    int N;
    cin >> N;
    vector<vector<int>> lights(N, vector<int>(5));

    // 输入处理
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < 5; j++) {
            cin >> lights[i][j];
        }
    }

    // 排序并输出结果
    vector<int> sorted_light_ids = sort_lights(N, lights);
    for (int i = 0; i < sorted_light_ids.size(); i++) {
        cout << sorted_light_ids[i] << " ";
    }
    cout << endl;

    return 0;
}
