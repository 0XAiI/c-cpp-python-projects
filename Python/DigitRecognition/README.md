# DigitRecognition

Handwritten digit recognition with a CNN, using TensorFlow/Keras and OpenCV.

## Features

- Trains a convolutional neural network on the MNIST dataset.
- Loads `model_cnn.h5` if it exists instead of retraining.
- Reads 28×28 grayscale images from `digits/`.
- Prints each prediction with confidence and displays the image with matplotlib.
- Prints final test loss and accuracy.

## Requirements

- Python 3
- tensorflow
- opencv-python
- numpy
- matplotlib

## Install

```bash
pip install tensorflow opencv-python numpy matplotlib
```

## Run

Run from the project folder so `digits/` and `model_cnn.h5` are found:

```bash
python main.py
```
