#pragma once
#include <stdexcept>

class JarvisError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class MemoryError : public JarvisError {
public:
    using JarvisError::JarvisError;
};

class FileError : public JarvisError {
public:
    using JarvisError::JarvisError;
};

class NeuralNetworkError : public JarvisError {
public:
    using JarvisError::JarvisError;
};