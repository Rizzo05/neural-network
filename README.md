# Neural Network Framework (C++)

An object-oriented neural network framework written in C++17. It builds a network out of reusable components (linear layers, ReLU activations, blocks) that all share one `forward()` interface, and currently supports forward propagation.

## Project Structure

| File | Description |
|------|-------------|
| `Module.h` / `Module.cpp` | Abstract base class defining the `forward()` interface and a virtual destructor |
| `LinearLayer.h` / `LinearLayer.cpp` | Fully connected layer computing `y = W·x + b` |
| `ReLUActivation.h` / `ReLUActivation.cpp` | ReLU activation that sets negative values to 0 |
| `Block.h` / `Block.cpp` | Ordered container of layers; passes data through them in sequence |
| `NeuralNetwork.h` / `NeuralNetwork.cpp` | Top-level container of blocks; runs the full forward pass and prints the model structure |
| `main.cpp` | Demo program that builds and runs a small network |
| `Makefile` | Build instructions |

## How It Works

- **Module** is the abstract base class. Every component implements `forward(const std::vector<double>&)` and returns a `std::vector<double>`.
- **LinearLayer** takes an input size and output size. Weights are initialized to 0.5 and biases to 0. It throws `std::invalid_argument` if a size is not positive or if the input length does not match.
- **ReLUActivation** copies the input and replaces every negative value with 0.
- **Block** is itself a `Module` that holds a list of layers. Each layer's output becomes the next layer's input.
- **NeuralNetwork** holds a list of blocks and runs the input through each one in order.

## Build and Run

```bash
make
./neuralnetwork
```

To remove build output:

```bash
make clean
```

## Example

`main.cpp` builds a network with one block containing a `LinearLayer(3, 2)` followed by a `ReLUActivation`:

```cpp
NeuralNetwork network;

Block* block = new Block();
network.addBlock(block);

block->addLayer(new LinearLayer(3, 2));
block->addLayer(new ReLUActivation());

std::vector<double> output = network.forward({2.0, 4.0, -1.0});
```

Expected output:

```
Block added to NeuralNetwork.
Layer added to Block.
Layer added to Block.
Neural Network Structure:
Block 0 - 2 layer(s)
Block Sizes:
Block 0 size: 2
NeuralNetwork forward pass started.
ReLUActivation applied.
Block forward pass completed.
Final Neural Network Output: 
2.5 2.5 
```

The result is 2.5 for each output because every weight is 0.5: 0.5 × (2 + 4 − 1) = 2.5.

## Extending the Framework

To add a new layer type, create a class that inherits from `Module`, implement `forward()`, and add it to a block with `addLayer()`.


