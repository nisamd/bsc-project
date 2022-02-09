#include <iostream>
#include <vector>
// #include <opencv4/opencv2/highgui.hpp>
// #include <opencv4/opencv2/imgproc.hpp>
#include <cassert>
#include "/home/nima/onnxruntime/include/onnxruntime/core/session/experimental_onnxruntime_cxx_api.h"

#include <array>

int dataPrinter(std::vector<std::string> names, std::vector<std::vector<int64_t>> shapes){
    int total_elements = 0;
    for (int i = 0; i < names.size(); i++){
        int total_elements_in_this_layer = 1;
        std::cout << i << "'th name: " << names[i] << "\n";
        std::cout << i << "'th shapes: \n";
        for (int j = 0; j < shapes[i].size(); j++){
            std::cout << shapes[i][j] << ", ";
            total_elements_in_this_layer *= shapes[i][j];
        }
        total_elements += total_elements_in_this_layer;
        std::cout << "\n";
    }
    std::cout << "----------------------- \n";
    return total_elements;
}

int main(){
    int M{640}, N{640}, C{3};
    // std::cin >> M >> N;


    Ort::Env env(ORT_LOGGING_LEVEL_WARNING, "example-model-exp");
    Ort::SessionOptions sess_opts;
    std::string model_file = "scrfd_10g_bnkps.onnx";

    auto providers = Ort::GetAvailableProviders();

    std::cout << "Available providers: ";
    // std::copy(begin(providers), end(providers), ostream_iterator<string>(std::cout    , " "));
    std::cout << "\n";

    Ort::Experimental::Session sess = Ort::Experimental::Session(env, model_file, sess_opts);

    std::vector<std::string> input_names = sess.GetInputNames();
    std::vector<std::vector<int64_t>> input_shapes = sess.GetInputShapes();
    std::cout << "Input's name and shape: \n";
    
    // print input name and shapes
    int total_input_elemetns = -1;
    total_input_elemetns = dataPrinter(input_names, input_shapes);

    std::vector<std::string> output_names = sess.GetOutputNames();
    std::vector<std::vector<int64_t>> output_shapes = sess.GetOutputShapes();
    int total_output_elemetns = -1;
    total_output_elemetns = dataPrinter(output_names, output_shapes);
    std::cout << "Total output elements: " << total_output_elemetns << "\n";

    auto input_shape = input_shapes[0];
    input_shape[2] = M;
    input_shape[3] = N;

    int total_number_elements = 1;
    for (int i = 0; i < input_shape.size(); i++){
        total_number_elements *= input_shape[i];
    }
    // std::cout << "total number of elements: " << total_number_elements << "\n";
    // std::cout << "data printer output " << total_input_elemetns << "\n";

    std::vector<float> input_tensor_values(total_number_elements);
    for (int i = 0; i < total_number_elements; i++){
        input_tensor_values[i] = rand() % 255;
    }
    // ONNX vector of tensors
    std::vector<Ort::Value> input_tensors;
    input_tensors.push_back(Ort::Experimental::Value::CreateTensor<float>
                            (input_tensor_values.data(), input_tensor_values.size(),
                            input_shape));

    // assert(input_tensors[0].IsTensor() &&
    //        input_tensors[0].GetTensorTypeAndShapeInfo().GetShape() == input_shape);

    try{
        Ort::RunOptions run_options{nullptr};
        // run_options.SetRunLogVerbosityLevel(ORT_LOGGING_LEVEL_VERBOSE);
        auto output_tensors = sess.Run(sess.GetInputNames(),
                                       input_tensors,
                                       sess.GetOutputNames(),
                                       run_options);
                                    
        assert(output_tensors.size() == sess.GetOutputNames().size() &&
               output_tensors[0].IsTensor());
        std::cout << "Inference done! \n";
        std::cout << output_tensors.size() << "\n"; 

        
        std::cout << *output_tensors[0].GetTensorMutableData<float>() << "\n";
    }
    catch (const Ort::Exception& e){
        std::cout << "Error: " << e.what() << "\n";
    }
    return 0;
}
