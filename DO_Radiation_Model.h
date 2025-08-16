#ifndef DO_RADIATION_MODEL_H
#define DO_RADIATION_MODEL_H

#include <vector>
#include <array>
#include <cmath>
#include <iostream>

// DO热辐射模型类
class DORadiationModel {
private:
    // 方向离散化参数
    int nTheta;           // 极角方向数
    int nPhi;             // 方位角方向数
    int nDirections;      // 总方向数
    
    // 方向权重和方向余弦
    std::vector<double> weights;           // 方向权重
    std::vector<std::array<double, 3>> directions;  // 方向余弦 (μ, η, ξ)
    
    // 物理参数
    double absorptionCoeff;    // 吸收系数
    double scatteringCoeff;    // 散射系数
    double emissivity;         // 发射率
    
    // 网格参数
    int nx, ny, nz;           // 网格数量
    double dx, dy, dz;        // 网格尺寸
    
    // 温度场和辐射强度场
    std::vector<std::vector<std::vector<double>>> temperature;      // 温度场
    std::vector<std::vector<std::vector<std::vector<double>>>> intensity;  // 辐射强度场
    
public:
    // 构造函数
    DORadiationModel(int nTheta = 4, int nPhi = 4);
    
    // 析构函数
    ~DORadiationModel();
    
    // 初始化方向离散化（按照Fluent S4, S6, S8规则）
    void initializeDirections();
    
    // 设置物理参数
    void setPhysicalParameters(double absCoeff, double scatCoeff, double emis);
    
    // 设置网格参数
    void setGridParameters(int nx, int ny, int nz, double dx, double dy, double dz);
    
    // 初始化温度场
    void initializeTemperatureField(double initialTemp);
    
    // 求解辐射传输方程
    void solveRadiationTransferEquation();
    
    // 计算边界条件
    void applyBoundaryConditions();
    
    // 计算源项
    double calculateSourceTerm(int i, int j, int k);
    
    // 获取辐射强度
    double getIntensity(int i, int j, int k, int dir) const;
    
    // 获取温度
    double getTemperature(int i, int j, int k) const;
    
    // 设置温度
    void setTemperature(int i, int j, int k, double temp);
    
    // 计算辐射热流
    std::array<double, 3> calculateRadiativeHeatFlux(int i, int j, int k);
    
    // 输出结果
    void outputResults() const;
    
private:
    // 辅助函数
    void setupS4Directions();   // S4方向离散化
    void setupS6Directions();   // S6方向离散化
    void setupS8Directions();   // S8方向离散化
    
    // 计算方向余弦
    void calculateDirectionCosines();
    
    // 求解单个方向的辐射传输方程
    void solveDirectionalEquation(int dir);
    
    // 计算空间离散化系数
    double calculateSpatialCoefficient(int i, int j, int k, int dir, int dim);
};

#endif // DO_RADIATION_MODEL_H