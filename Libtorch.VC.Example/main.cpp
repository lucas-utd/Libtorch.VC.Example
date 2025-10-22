// Libtorch.VC.Example.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <torch/torch.h>
#include <iostream>

int main()
{
    // Check if CUDA is available
    if (!torch::cuda::is_available()) {
        std::cout << "CUDA is not available. Exiting.\n";
        return 1;
    } else {
        std::cout << "CUDA is available! Running on GPU.\n";
	}

    // Create a tensor on CUDA
    torch::Tensor tensor = torch::rand({3, 3}, torch::device(torch::kCUDA));
    std::cout << "Tensor on CUDA:\n" << tensor << "\n";

    // Perform a simple operation (e.g., add 1)
    torch::Tensor result = tensor + 1;
    std::cout << "Result after adding 1:\n" << result << "\n";

    // Move tensor back to CPU and print
    torch::Tensor cpu_result = result.to(torch::kCPU);
    std::cout << "Result on CPU:\n" << cpu_result << "\n";

    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
