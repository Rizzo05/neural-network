#include "NeuralNetwork.h" //include neural network header
#include "Block.h" //include block header
#include "LinearLayer.h" //include linear layer header
#include "ReLUActivation.h" //include ReLU header
#include <iostream>
#include <stdexcept>
#include <vector>
using namespace std;

int main() {

    try {
        //create neural network
        NeuralNetwork network;

        //create a block for the network
        //(network takes ownership once the block is added)
        Block* block = new Block();
        network.addBlock(block);

        //add linear layer with 3 inputs and 2 outputs
        block->addLayer(new LinearLayer(3, 2));

        //add ReLU activation layer
        block->addLayer(new ReLUActivation());

        //display neural network structure
        network.printModel();
        network.printBlockSizes();

        //initialize input values
        vector<double> input = {2.0, 4.0, -1.0};

        //perform forward propagation
        vector<double> output = network.forward(input);

        //display final output
        cout << "Final Neural Network Output: " << endl;

        for (double value : output) {
            cout << value << " ";
        }

        cout << endl;
    }
    catch (const exception& e) {
        //report any error (e.g. bad layer size or input size)
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}
