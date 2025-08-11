#pragma once
#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <opencv2/opencv.hpp>
#include <algorithm>
#include <stdexcept>
#include <utility> // 对于 std::pair
#include<fstream>
#include "gdal.h"
#include "gdal_priv.h"
#include "gdalwarper.h"
#include "cpl_conv.h"
#include <limits>

using namespace std;
using namespace cv;

constexpr double EPSILON = 1e-12;

// 控制点结构体
struct GCP {
    double x, y;     // 原始影像坐标
    double X, Y;     // 目标坐标
};

class ImageRegistration {
private:
//public:
    int method;
    int coeffSize = 9;
    vector<GCP> points;
    vector<double> a, b; //初始化，存储x、y的变换系数
    vector<double> aInv, bInv;

    cv::Vec3b inter_linear(double row, double col, const cv::Mat& img) {
        cv::Vec3b vec3b;
        double x = col, y = row;
        int x1 = static_cast<int>(col), y1 = static_cast<int>(row);

        // 边界检查
        if (y1 < 0 || y1 >= img.rows - 1 || x1 < 0 || x1 >= img.cols - 1) {
            vec3b[0] = vec3b[1] = vec3b[2] = 0;
            return vec3b;
        }

        int x2 = x1 + 1, y2 = y1 + 1;
        cv::Vec3b q11 = img.at<cv::Vec3b>(y1, x1);
        cv::Vec3b q12 = img.at<cv::Vec3b>(y2, x1);
        cv::Vec3b q21 = img.at<cv::Vec3b>(y1, x2);
        cv::Vec3b q22 = img.at<cv::Vec3b>(y2, x2);

        for (int i = 0; i < 3; ++i) { // 三通道BGR
            double r1 = (x2 - x) * q11[i] + (x - x1) * q21[i];
            double r2 = (x2 - x) * q12[i] + (x - x1) * q22[i];
            double p = (y2 - y) * r1 + (y - y1) * r2;
            vec3b[i] = cv::saturate_cast<uchar>(p);
        }
        return vec3b;
    }

public:
    double geoTransform[6];
   double minX, maxX, minY, maxY;  // 变换后的图像范围
    // 单一的构造函数
    ImageRegistration(const vector<GCP>& points, int method): points(points), method(method)
    {
        // 根据方法类型初始化不同的系数数组大小
        if (method == 1) { // 仿射变换
            if (points.size() < 3) {
                throw runtime_error("仿射变换至少需要3个控制点进行拟合。");
            }
            coeffSize = 3;
        }
        else if (method == 3) {//单应性矩阵
            if (points.size() < 4) {
                throw runtime_error("单应性矩阵法至少需要4个控制点进行拟合。");
            }
        }
        else if (method == 2) { // 多项式法
            if (points.size() < 6) {
                throw runtime_error("二阶多项式法至少需要6个控制点进行拟合。");
            }
            coeffSize = 6;
        }
        else {
            throw runtime_error("不支持的方法类型");
        }
        // 统一初始化系数数组
        a.assign(coeffSize, 0.0);
        b.assign(coeffSize, 0.0);
    }
    double computeRMSE(const vector<GCP>& points, const string& tag,int n) const;//精度评定
    void printCoefficients(int n)const;//打印系数矩阵    
    void solveLinearSystem(const double A[3][3],const double b[3], double& x0, double& x1, double& x2);

    /**-----------------------------------------------仿射变换-----------------------------------------------**/
    void computeAffine(); // 解算仿射变换系数
    pair <double, double> applyAffTrans(double src_x, double src_y)const; //应用仿射变换
    pair<double, double> applyAffInvTrans(double dst_x, double dst_y) const;//逆向仿射变换

    /**-----------------------------------------------二阶多项式变换-----------------------------------------------**/
    void computeTerms(double x, double y, double terms[6]);//计算A矩阵某行
    pair<double, double> polynomialSecondTransform(double x, double y)const;  // 应用变换：将 (x, y) 映射到 (X, Y)
    void jacobiSVD(double A[6][6], double V[6][6], double d[6]);//特征值和特征向量计算（用于SVD）
    void transformCoeff(const double c[6], double a[6],double meanX, double meanY,double rangeX, double rangeY);
    bool solveQR(double A[6][6], double B[6], double x[6]);
    void polynomialSecond();

    /*--------------------------------------------单应性矩阵--------------------------------------------*/
    void matMul(double* C, const double* A, const double* B, int m, int p, int n);
    vector<double> solveSVD(const double* A, int rows, int cols);
    vector<double> solveHomography(const vector<GCP>& points);
    pair<double, double> applyHomography(const GCP& point, const std::vector<double>& H);
    pair<double, double> computeReprojectionError(const GCP& point, const std::vector<double>& H);
    void printHomography(const vector<double>& H);
    void printHomoRMSE(vector<GCP>& points, vector<double> H);
   
    bool invert3x3(const double mat[9], double inv[9]);
    vector<double> invertHomography(const std::vector<double>& H);
    pair<double, double> applyHomographyInverse(double X, double Y, const std::vector<double>& H);

    
    /*--------------------------------------------重采样--------------------------------------------*/
   pair<double, double> polySecInvTrans(double X, double Y,double tol,int max_iter) const;
   vector<uchar> bilinearInterpolate(const Mat& img, double x, double y);
   void pixelToGeo(double u, double v, double geoTransform[], double& lon, double& lat);
   //void resPolySec(string& inputPath, string& baseMapPath, string& outputPath);
   void resamplePoly(string& inputPath, string& baseMapPath, string& outputPath, int n);

   pair<double, double> applyHomo(double x, double y, const std::vector<double>& H);

   void resampleHomo(string& inputPath, string& baseMapPath, string& outputPath, vector<double>& H);
};


