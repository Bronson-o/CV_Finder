#include <opencv2/opencv.hpp>   // Основна бібліотека OpenCV
#include <iostream>             // Для виводу в консоль

int main(int argc, char* argv[])
{
    // Імена файлів (можна передати через аргументи командного рядка)
    std::string filename = (argc >= 2) ? argv[1] : "3.jpg";
    std::string filename2 = (argc >= 3) ? argv[2] : "444.png";

    std::cout << "[i] image: " << filename << std::endl;
    std::cout << "[i] template: " << filename2 << std::endl;

    // Завантаження зображень
    cv::Mat image = cv::imread(filename, cv::IMREAD_COLOR);
    cv::Mat templ = cv::imread(filename2, cv::IMREAD_COLOR);

    // Перевірка, чи зображення успішно завантажені
    if (image.empty() || templ.empty())
    {
        std::cout << "Error loading images!" << std::endl;
        return -1;
    }

    // Показ оригінального зображення та шаблону
    cv::imshow("original", image);
    cv::imshow("template", templ);

    // Розмір матриці результату (для збереження значень співпадіння)
    int result_cols = image.cols - templ.cols + 1;
    int result_rows = image.rows - templ.rows + 1;

    cv::Mat result(result_rows, result_cols, CV_32FC1);

    // Пошук шаблону на зображенні (метод різниці квадратів)
    cv::matchTemplate(image, templ, result, cv::TM_SQDIFF);

    // Пошук мінімального та максимального значення
    double minVal, maxVal;
    cv::Point minLoc, maxLoc;
    cv::minMaxLoc(result, &minVal, &maxVal, &minLoc, &maxLoc);

    // Малюємо прямокутник у місці найкращого співпадіння
    cv::rectangle(image,
        minLoc,
        cv::Point(minLoc.x + templ.cols, minLoc.y + templ.rows),
        cv::Scalar(255, 0, 0),  // Червоний колір
        2);

    // Показ результату
    cv::imshow("Match", image);

    // Очікування натискання клавіші
    cv::waitKey(0);

    return 0;
}