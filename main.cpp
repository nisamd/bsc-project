// some predefined modes - set 1 to enable and 0 to disable
#define USE_TENSSORRT 0
#define ENABLE_PROFILING 0

#include <iostream>
// #include <opencv4/opencv2/highgui.hpp>
// #include <opencv4/opencv2/imgproc.hpp>
#include <string>
#include <vector>
#include <time.h>
// must specify library header file path with -I flag and object file path with -L flag and 
// object file name with -l (-lonnxruntime). These are all done in the Makefile
#include <include/onnxruntime_cxx_api.h>
#include <include/tensorrt_provider_factory.h>

using namespace std;

void vectorPrinter(vector<string> v, string name){
    // prints vector of string - used for IO printing
    cout << name << ": \n";
    for (int i = 0; i < v.size(); i++){
        cout << v[i] << ", ";
    }
    cout << "\n";
}

void printProviders(){
    // prints available providers 
    vector<string> providers = Ort::GetAvailableProviders();
    cout << "Available providers: ";
    for (auto& p : providers) {
        cout << p << " ";
    }
    cout << "\n";
}

vector<string> getModelInputNames(Ort::Session& session, const size_t in_num){
    // Extracts model input names
    vector<string> input_names;
    Ort::AllocatorWithDefaultOptions allocator;
    for (int i = 0; i < in_num; i++) {
        char* input_name = session.GetInputName(i, allocator);
        input_names.push_back(input_name);
        allocator.Free(input_name);
    }
    return input_names;
}

vector<string> getModelOutputNames(Ort::Session& sess, const size_t out_num){
    // Extracts model input names
    vector<string> output_names;
    Ort::AllocatorWithDefaultOptions allocator;
    for (int i = 0; i < out_num; i++) {
        char* output_name = sess.GetOutputName(i, allocator);
        output_names.push_back(output_name);
        allocator.Free(output_name);
    }
    return output_names;
}


int main(int argc, char* argv[]){
    // 1 -> GPU, 0 -> CPU
    if (argc != 5){
        cout << "Error in input arguments, must be 4: M N [1 or 0] \n";
        return -1;
    }

    int M, N, C{3}, is_GPU, batch_size;
    M = stoi(argv[1]);
    N = stoi(argv[2]);
    is_GPU = stoi(argv[3]);
    batch_size = stoi(argv[4]);

    Ort::Env env(ORT_LOGGING_LEVEL_WARNING, "example-model-exp");
    // Uncomment the following line to enable printing available providers
    //printProviders();
    Ort::SessionOptions sess_options;
    // sess_options.SetGraphOptimizationLevel(GraphOptimizationLevel::ORT_ENABLE_ALL);
    if (is_GPU){
        Ort::ThrowOnError(OrtSessionOptionsAppendExecutionProvider_CUDA(sess_options, 0));
        if (USE_TENSSORRT){
            cout << "Using CUDA and Tesnsorrt \n";
            Ort::ThrowOnError(OrtSessionOptionsAppendExecutionProvider_Tensorrt(sess_options, 0));
        }
        else 
            cout << "Using CUDA ... \n";
        // you can use chrome://tracing to view the json file
        if (ENABLE_PROFILING)
            sess_options.EnableProfiling("./profiles/scrfd-gpu.json");
    }
    else{
        // Uncomment the following to enable profiling
        if (ENABLE_PROFILING)
            sess_options.EnableProfiling("./profiles/scrfd-cpu.json");
        cout << "Using CPU ... \n";
    }
    Ort::Session sess{env, "./scrfd_10g_bnkps.onnx", sess_options};
    
    const size_t input_num = sess.GetInputCount();
    const size_t output_num = sess.GetOutputCount();


    vector<string> input_names = getModelInputNames(sess, input_num);
    vector<string> output_names = getModelOutputNames(sess, output_num);

    vectorPrinter(input_names, "input_names");
    vectorPrinter(output_names, "output_names");

    vector<int64_t> input_shape = sess.GetInputTypeInfo(0).GetTensorTypeAndShapeInfo().GetShape();

    input_shape[0] = batch_size;
    input_shape[2] = M;
    input_shape[3] = N;

    int total_number_elements = batch_size * C * M * N;
    // generate random input
    vector<float> input_tensor_values(total_number_elements);
    for (int i = 0; i < total_number_elements; i++){
        input_tensor_values[i] = rand() % 255;
    }
    
    auto memory_info = Ort::MemoryInfo::CreateCpu(OrtArenaAllocator, OrtMemTypeCPU);
    // create input tesnor
    auto input_tensor = Ort::Value::CreateTensor<float>(memory_info, 
                                                        input_tensor_values.data(), 
                                                        input_tensor_values.size(), 
                                                        input_shape.data(), 
                                                        input_shape.size());
    
    Ort::RunOptions run_opts{nullptr};
    
    // convert to const char* from string vector
    const char* input_names_arr[input_num];
    const char* output_names_arr[output_num];
    
    for(int i = 0; i < input_num; i++){
        input_names_arr[i] = input_names[i].c_str();
    }
    for(int i = 0; i < output_num; i++){
        output_names_arr[i] = output_names[i].c_str();
    }

    // measuring inference time:
    clock_t start, end;
    start = clock();
    vector<Ort::Value> output_values = sess.Run(run_opts, 
                                                     input_names_arr, 
                                                     &input_tensor, 
                                                     input_num,
                                                     output_names_arr, 
                                                     output_num);    
    end = clock();
    cout << "Time taken: " << double(end - start) / double(CLOCKS_PER_SEC) << "\n";
    
    // monitoring output:
    Ort::Value& output_1 = output_values[0];
    const float* output_val = output_1.GetTensorMutableData<float>();
    const size_t floats_size = output_1.GetTensorTypeAndShapeInfo().GetElementCount();
    cout << "Test data: " << output_val[0] << "\n";
    
    cout << "Done! \n";
    return 0;
}
