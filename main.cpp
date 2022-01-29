#include <iostream>
#include <vector>
#include <opencv4/opencv2/highgui.hpp>
#include <opencv4/opencv2/imgproc.hpp>
#include "/home/nima/onnxruntime/include/onnxruntime/core/session/experimental_onnxruntime_cxx_api.h"

void dataPrinter(std::vector<std::string> names, std::vector<std::vector<int64_t>> shapes){
for (int i = 0; i < names.size(); i++){
    std::cout << i << "'th name: " << names[i] << "\n";
    std::cout << i << "'th shapes: \n";
    for (int j = 0; j < shapes[i].size(); j++)
        std::cout << shapes[i][j] << ", ";
        std::cout << "\n";
    }
    std::cout << "----------------------- \n";
    return;
}

int main(){
    int M{96}, N{96};

    // cv::Mat img, img_resized;
    // img = cv::imread("1.jpg", cv::IMREAD_COLOR);

    // cv::resize(img, img_resized, cv::Size(), 0.2, 0.2, cv::INTER_AREA);
    // std::cout << img.size() << "\n";
    // std::cout << cv::Range(1, 3) << "\n";
    // std::cout << img(cv::Range(0, 1), cv::Range(0, 5)) << "\n";
    cv::Mat test_img(M, N, CV_8UC3, cv::Scalar(0, 128, 255));
    // std::cout << test_img.size() << "\n" << test_img(cv::Range(0, M), cv::Range(0, N)) << "\n" << "\n";
  
    // // std::cout << img_resized[0][0] << "\n";  

    Ort::Env env(ORT_LOGGING_LEVEL_WARNING, "genderage-model");
    Ort::SessionOptions sess_opts;
    // model's name
    std::string model_file = "./genderage.onnx";
    Ort::Experimental::Session sess = Ort::Experimental::Session(env, model_file, sess_opts);

    std::vector<std::string> input_names = sess.GetInputNames();
    std::vector<std::vector<int64_t>> input_shapes = sess.GetInputShapes();
    std::cout << "Model's inputs names: \n";

    dataPrinter(input_names, input_shapes);

    return 0;
}