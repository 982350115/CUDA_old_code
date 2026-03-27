#pragma once
extern "C" void ExecuteGPUDexelization(
    int numWidth, int numHeight, 
    int axis, double interval, 
    double min_x, double min_y, double min_z, 
    float* h_vertices, int* h_indices, int numTriangles, 
    void* outDexelSet); 
