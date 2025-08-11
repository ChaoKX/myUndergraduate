#include"ImageRegistration.h"
#include<iomanip>

//计算RMSE
double ImageRegistration::computeRMSE(const vector<GCP>& points, const string& tag, int n) const {
    double sum_err = 0;
    cout << "\n[" << tag << "] 残差列表:\n";

    if (n == 1) {
        int j = 0;
        for (const auto& pt : points) {
            pair<double, double> xy = applyAffTrans(pt.x, pt.y);
            double ex = pt.X - xy.first;
            double ey = pt.Y - xy.second;
            double rmse = sqrt(ex * ex + ey * ey);
            cout << j << "   dx:" << ex << ";  dy:" << ey << ";  rmse:" << rmse << endl;
            //cout << j <<" " << ex << " " << ey << " " << rmse << endl;
 /*           cout << j << " （" << pt.X << "," << pt.Y << ")-->" << "(" <<
                xy.first << xy.second << ")" << ex << " " << ey << " " << rmse << endl;*/

            double err = sqrt(ex * ex + ey * ey);
            sum_err += err * err;
            j++;
        }
    }else if(n==2){
        for (size_t i = 0; i < points.size(); ++i) {
            auto [Xp, Yp] = polynomialSecondTransform(points[i].x, points[i].y);
            double ex = points[i].X - Xp;
            double ey = points[i].Y - Yp;
            double rmse = sqrt(ex * ex + ey * ey);
            cout << i << ":" << points[i].x << "   dx:" << ex << ";  dy:" << ey << ";  rmse:" << rmse << endl;
            //cout << i <<" （"<<points[i].x<<","<< points[i].y <<")-->" <<"("<<
            //    Xp<<","<< Yp << ")" << ex << " " << ey << " " << rmse << endl;

            double err = sqrt(ex * ex + ey * ey);
            sum_err += err * err;

        }
    }


    double rmse = sqrt(sum_err / points.size());
    cout<<"RMSE:" << rmse << endl;
    return rmse;
}

//打印系数
void ImageRegistration::printCoefficients(int n)const {
    cout << fixed << setprecision(6);
    cout << "X的参数系数为：" << endl;
    if (n == 2) {
        for (int i = 0; i < 6; ++i) cout << a[i] << (i < 5 ? ", " : "\n");
    }
    else {
        for (int i = 0; i < 3; ++i) cout << a[i] << (i < 2 ? ", " : "\n");
    }

    cout << "Y的参数系数为："<<endl;
    if (n == 2) {
        for (int i = 0; i < 6; ++i) cout << b[i] << (i < 5 ? ", " : "\n");
    }
    else {
        for (int i = 0; i < 3; ++i) cout << b[i] << (i < 2 ? ", " : "\n");
    }
}

/*-------------------------------------------------仿射变换-------------------------------------------------*/
void ImageRegistration::computeAffine()
{   //初始化
    double AtA[3][3] = { {0} };
    double Atb_x[3] = { 0 };
    double Atb_y[3] = { 0 };
    // 构建正规方程矩阵
    for (const auto& pt : points) {
        const double w = 1.0; // 设计矩阵中第一项为1
        const double x = pt.x;
        const double y = pt.y;

        // 更新AtA矩阵元素
        AtA[0][0] += w * w;
        AtA[0][1] += w * x;
        AtA[0][2] += w * y;

        AtA[1][0] += x * w;
        AtA[1][1] += x * x;
        AtA[1][2] += x * y;

        AtA[2][0] += y * w;
        AtA[2][1] += y * x;
        AtA[2][2] += y * y;

        // 更新Atb向量元素
        Atb_x[0] += w * pt.X;
        Atb_x[1] += x * pt.X;
        Atb_x[2] += y * pt.X;

        Atb_y[0] += w * pt.Y;
        Atb_y[1] += x * pt.Y;
        Atb_y[2] += y * pt.Y;
    }

    // 分别解算x和y方程组
    solveLinearSystem(AtA, Atb_x, a[0], a[1], a[2]);
    solveLinearSystem(AtA, Atb_y, b[0], b[1], b[2]);
}

void ImageRegistration::solveLinearSystem(const double A[3][3],
    const double b[3],
    double& x0, double& x1, double& x2) {
    // 创建系数矩阵和向量的副本
    double mat[3][3];
    double vec[3];

    for (int i = 0; i < 3; i++) {
        vec[i] = b[i];
        for (int j = 0; j < 3; j++) {
            mat[i][j] = A[i][j];
        }
    }

    // 前向消元
    for (int pivot = 0; pivot < 2; pivot++) {
        // 寻找主元行（避免除零）
        int max_row = pivot;
        for (int i = pivot + 1; i < 3; i++) {
            if (std::abs(mat[i][pivot]) > std::abs(mat[max_row][pivot])) {
                max_row = i;
            }
        }

        // 交换行
        if (max_row != pivot) {
            for (int j = pivot; j < 3; j++) {
                std::swap(mat[pivot][j], mat[max_row][j]);
            }
            std::swap(vec[pivot], vec[max_row]);
        }

        // 消元
        for (int i = pivot + 1; i < 3; i++) {
            double factor = mat[i][pivot] / mat[pivot][pivot];
            for (int j = pivot; j < 3; j++) {
                mat[i][j] -= factor * mat[pivot][j];
            }
            vec[i] -= factor * vec[pivot];
        }
    }

    // 回代求解
    x2 = vec[2] / mat[2][2];
    x1 = (vec[1] - mat[1][2] * x2) / mat[1][1];
    x0 = (vec[0] - mat[0][1] * x1 - mat[0][2] * x2) / mat[0][0];
}

// 应用仿射变换
pair <double,double> ImageRegistration::applyAffTrans(double src_x, double src_y)const {
    double dst_x, dst_y;
    dst_x = a[0] + a[1] * src_x + a[2] * src_y;
    dst_y = b[0] + b[1] * src_x + b[2] * src_y;

    return{ dst_x,dst_y };
}


pair<double, double> ImageRegistration::applyAffInvTrans(double dst_x, double dst_y) const {
    // 计算系数行列式
    double det = a[1] * b[2] - a[2] * b[1];

    // 检查行列式是否为奇异
    const double epsilon = 1e-10;
    if (std::abs(det) < epsilon) {
        // 行列式接近0，返回无效值
        double nan = std::numeric_limits<double>::quiet_NaN();
        return { nan, nan };
    }

    // 坐标平移分量
    double dxt = dst_x - a[0];
    double dyt = dst_y - b[0];

    // 克莱姆法则求解
    double src_x = (dxt * b[2] - dyt * a[2]) / det;
    double src_y = (dyt * a[1] - dxt * b[1]) / det;

    return { src_x, src_y };
}

/*-------------------------------------------------二阶多项式-------------------------------------------------*/
void ImageRegistration::computeTerms(double x, double y, double terms[6]) {
    terms[0] = 1;
    terms[1] = x;
    terms[2] = y;
    terms[3] = x * x;
    terms[4] = x * y;
    terms[5] = y * y;
}

// 特征值和特征向量计算（用于SVD）
void ImageRegistration::jacobiSVD(double A[6][6], double V[6][6], double d[6]) {
    // 初始化V为单位矩阵
    std::memset(V, 0, sizeof(double) * 36);
    for (int i = 0; i < 6; i++) V[i][i] = 1.0;

    double B[6][6];
    std::memcpy(B, A, sizeof(B));

    for (int iter = 0; iter < 50; iter++) {
        double max_offdiag = 0.0;
        int p = 0, q = 0;
        for (int i = 0; i < 5; i++) {
            for (int j = i + 1; j < 6; j++) {
                if (fabs(B[i][j]) > max_offdiag) {
                    max_offdiag = fabs(B[i][j]);
                    p = i; q = j;
                }
            }
        }

        if (max_offdiag < EPSILON) break;

        double theta = 0.5 * atan2(2 * B[p][q], B[q][q] - B[p][p]);
        double c = cos(theta);
        double s = sin(theta);

        // 更新B
        double Bpp = B[p][p] * c * c + B[q][q] * s * s + 2 * B[p][q] * c * s;
        double Bqq = B[p][p] * s * s + B[q][q] * c * c - 2 * B[p][q] * c * s;
        double Bpq = (B[q][q] - B[p][p]) * c * s + B[p][q] * (c * c - s * s);

        // 更新行列p和q
        B[p][p] = Bpp;
        B[q][q] = Bqq;
        B[p][q] = Bpq;
        B[q][p] = Bpq;

        for (int k = 0; k < 6; k++) {
            if (k == p || k == q) continue;
            double Bkp = B[k][p];
            double Bkq = B[k][q];
            B[k][p] = Bkp * c + Bkq * s;
            B[p][k] = B[k][p];
            B[k][q] = -Bkp * s + Bkq * c;
            B[q][k] = B[k][q];
        }

        // 更新V
        for (int k = 0; k < 6; k++) {
            double Vkp = V[k][p];
            double Vkq = V[k][q];
            V[k][p] = Vkp * c + Vkq * s;
            V[k][q] = -Vkp * s + Vkq * c;
        }
    }

    // 提取奇异值
    for (int i = 0; i < 6; i++) {
        d[i] = sqrt(fabs(B[i][i]));
    }
}

void ImageRegistration::transformCoeff(const double c[6], double a[6],
    double meanX, double meanY,
    double rangeX, double rangeY)
{
    a[5] = c[5] / (rangeY * rangeY);
    a[4] = c[4] / (rangeX * rangeY);
    a[3] = c[3] / (rangeX * rangeX);
    a[2] = c[2] / rangeY - c[4] * meanX / (rangeX * rangeY)
        - 2 * a[5] * meanY;
    a[1] = c[1] / rangeX - c[4] * meanY / (rangeX * rangeY)
        - 2 * a[3] * meanX;
    a[0] = c[0] - a[1] * meanX - a[2] * meanY
        - a[3] * meanX * meanX - a[4] * meanX * meanY - a[5] * meanY * meanY;
}


bool ImageRegistration::solveQR(double A[6][6], double B[6], double x[6]) {
    double Q[6][6] = { {0} };
    double R[6][6] = { {0} };

    // 初始化Q和R
    for (int j = 0; j < 6; j++) {
        // 计算列向量
        double v[6];
        for (int i = 0; i < 6; i++) {
            v[i] = A[i][j];
        }

        // Gram-Schmidt正交化
        for (int k = 0; k < j; k++) {
            R[k][j] = 0.0;
            for (int i = 0; i < 6; i++) {
                R[k][j] += Q[i][k] * A[i][j];
            }
            for (int i = 0; i < 6; i++) {
                v[i] -= R[k][j] * Q[i][k];
            }
        }

        // 归一化
        double norm = 0.0;
        for (int i = 0; i < 6; i++) norm += v[i] * v[i];
        norm = sqrt(norm);

        if (norm < EPSILON) return false;

        R[j][j] = norm;
        for (int i = 0; i < 6; i++) {
            Q[i][j] = v[i] / norm;
        }
    }

    // 解方程组: R x = Q^T B
    double y[6] = { 0 };
    for (int j = 0; j < 6; j++) {
        for (int i = 0; i < 6; i++) {
            y[j] += Q[i][j] * B[i];
        }
    }

    // 回代求解
    for (int i = 5; i >= 0; i--) {
        x[i] = y[i];
        for (int j = i + 1; j < 6; j++) {
            x[i] -= R[i][j] * x[j];
        }
        if (fabs(R[i][i]) < EPSILON) return false;
        x[i] /= R[i][i];
    }
    return true;
}

void ImageRegistration::polynomialSecond() {
    const int n = points.size();
    
    // 1. 数据归一化
    double minX = points[0].x, maxX = points[0].x;
    double minY = points[0].y, maxY = points[0].y;
    for (const auto& pt : points) {
        minX = std::min(minX, pt.x);
        maxX = std::max(maxX, pt.x);
        minY = std::min(minY, pt.y);
        maxY = std::max(maxY, pt.y);
    }
    double meanX = (minX + maxX) * 0.5;
    double meanY = (minY + maxY) * 0.5;
    double rangeX = std::max(maxX - minX, 1.0);
    double rangeY = std::max(maxY - minY, 1.0);

    // 2. 构建正规方程
    double A[6][6] = { {0} };
    double Bx[6] = { 0 }, By[6] = { 0 };

    for (const auto& pt : points) {
        double u = (pt.x - meanX) / rangeX;
        double v = (pt.y - meanY) / rangeY;

        double terms[6];
        computeTerms(u, v, terms);

        for (int i = 0; i < 6; ++i) {
            Bx[i] += terms[i] * pt.X;
            By[i] += terms[i] * pt.Y;
            for (int j = 0; j < 6; ++j) {
                A[i][j] += terms[i] * terms[j];
            }
        }
    }

    // 3. 求解系数
    double coeffX[6], coeffY[6];
    solveQR(A, Bx, coeffX);
    solveQR(A, By, coeffY);

    // 4. 系数逆变换 (修复：使用函数正确返回结果)
    double origCoeffX[6];
    double origCoeffY[6];
    transformCoeff(coeffX, origCoeffX, meanX, meanY, rangeX, rangeY);
    transformCoeff(coeffY, origCoeffY, meanX, meanY, rangeX, rangeY);

    // 5. 存储结果
    a.assign(origCoeffX, origCoeffX + 6);
    b.assign(origCoeffY, origCoeffY + 6);

}

// 应用变换：将 (x, y) 映射到 (X, Y)
pair<double, double> ImageRegistration::polynomialSecondTransform(double x, double y)const{
    double terms[6] = { 1, x, y, x * x, x * y, y * y };
    double X = 0.0, Y = 0.0;
    for (int i = 0; i < 6; ++i) {
        X += a[i] * terms[i];
        Y += b[i] * terms[i];
    }
    return { X, Y };
}


/*--------------------------------------------单应性矩阵--------------------------------------------*/
// 优化的矩阵乘法 (A[m][p] * B[p][n] = C[m][n])
void ImageRegistration::matMul(double* C, const double* A, const double* B, int m, int p, int n) {
    std::memset(C, 0, m * n * sizeof(double));
    for (int i = 0; i < m; ++i) {
        for (int k = 0; k < p; ++k) {
            double a_ik = A[i * p + k];
            for (int j = 0; j < n; ++j) {
                C[i * n + j] += a_ik * B[k * n + j];
            }
        }
    }
}


// 修正的奇异值分解求解
vector<double> ImageRegistration::solveSVD(const double* A, int rows, int cols) {
    // 计算 A^T * A
    double* ATA = new double[cols * cols]();

    for (int i = 0; i < cols; i++) {
        for (int j = 0; j < cols; j++) {
            for (int k = 0; k < rows; k++) {
                ATA[i * cols + j] += A[k * cols + i] * A[k * cols + j];
            }
        }
    }

    // 初始化特征向量矩阵
    double* V = new double[cols * cols]();
    for (int i = 0; i < cols; i++) {
        V[i * cols + i] = 1.0;
    }

    // Jacobi 迭代
    const int maxIter = 100;
    for (int iter = 0; iter < maxIter; iter++) {
        double maxOffDiag = 0.0;
        int p = 0, q = 1;

        // 寻找最大非对角元素
        for (int i = 0; i < cols; i++) {
            for (int j = i + 1; j < cols; j++) {
                double val = std::abs(ATA[i * cols + j]);
                if (val > maxOffDiag) {
                    maxOffDiag = val;
                    p = i;
                    q = j;
                }
            }
        }

        if (maxOffDiag < 1e-12) break;

        // 计算旋转角度 - 修复M_PI_4未定义问题
        double diff = ATA[q * cols + q] - ATA[p * cols + p];
        double theta = 0.0;

        if (std::abs(diff) < 1e-10) {
            // 当对角线元素几乎相等时使用45度角
            theta = (ATA[p * cols + q] > 0) ? 0.7853981633974483 : -0.7853981633974483;
        }
        else {
            // 否则直接计算角度
            theta = 0.5 * std::atan2(2.0 * ATA[p * cols + q], diff);
        }

        double c = std::cos(theta);
        double s = std::sin(theta);

        // 更新 ATA 的行和列
        for (int i = 0; i < cols; i++) {
            if (i != p && i != q) {
                // 更新第p列和第q列
                double a_ip = ATA[p * cols + i];
                double a_iq = ATA[q * cols + i];
                ATA[p * cols + i] = c * a_ip - s * a_iq;
                ATA[i * cols + p] = ATA[p * cols + i];
                ATA[q * cols + i] = s * a_ip + c * a_iq;
                ATA[i * cols + q] = ATA[q * cols + i];
            }
        }

        // 更新对角元素
        double a_pp = ATA[p * cols + p];
        double a_pq = ATA[p * cols + q];
        double a_qq = ATA[q * cols + q];

        ATA[p * cols + p] = c * c * a_pp - 2 * c * s * a_pq + s * s * a_qq;
        ATA[q * cols + q] = s * s * a_pp + 2 * c * s * a_pq + c * c * a_qq;
        ATA[p * cols + q] = ATA[q * cols + p] = (c * c - s * s) * a_pq + c * s * (a_pp - a_qq);

        // 更新特征向量
        for (int i = 0; i < cols; i++) {
            double v_ip = V[i * cols + p];
            double v_iq = V[i * cols + q];

            V[i * cols + p] = c * v_ip - s * v_iq;
            V[i * cols + q] = s * v_ip + c * v_iq;
        }
    }

    // 找到最小特征值对应的特征向量
    int minIdx = 0;
    double minEigenvalue = ATA[0];
    for (int i = 1; i < cols; i++) {
        if (ATA[i * cols + i] < minEigenvalue) {
            minEigenvalue = ATA[i * cols + i];
            minIdx = i;
        }
    }

    std::vector<double> solution(cols);
    for (int i = 0; i < cols; i++) {
        solution[i] = V[i * cols + minIdx];
    }

    // 清理内存
    delete[] ATA;
    delete[] V;

    return solution;
}

vector<double> ImageRegistration::solveHomography(const std::vector<GCP>& points) {
        const int numPoints = points.size();

        // 计算变换矩阵
        double src_min_x = points[0].x, src_max_x = points[0].x;
        double src_min_y = points[0].y, src_max_y = points[0].y;
        double dst_min_X = points[0].X, dst_max_X = points[0].X;
        double dst_min_Y = points[0].Y, dst_max_Y = points[0].Y;

        for (const auto& p : points) {
            src_min_x = std::min(src_min_x, p.x);
            src_max_x = std::max(src_max_x, p.x);
            src_min_y = std::min(src_min_y, p.y);
            src_max_y = std::max(src_max_y, p.y);
            dst_min_X = std::min(dst_min_X, p.X);
            dst_max_X = std::max(dst_max_X, p.X);
            dst_min_Y = std::min(dst_min_Y, p.Y);
            dst_max_Y = std::max(dst_max_Y, p.Y);
        }

        double src_center_x = (src_min_x + src_max_x) / 2.0;
        double src_center_y = (src_min_y + src_max_y) / 2.0;
        double src_scale = 1.0 / std::max(src_max_x - src_min_x, src_max_y - src_min_y);

        double dst_center_X = (dst_min_X + dst_max_X) / 2.0;
        double dst_center_Y = (dst_min_Y + dst_max_Y) / 2.0;
        double dst_scale = 1.0 / std::max(dst_max_X - dst_min_X, dst_max_Y - dst_min_Y);

        // 当只有1个点时避免除以零
        if (src_max_x - src_min_x < 1e-10) src_scale = 1.0;
        if (src_max_y - src_min_y < 1e-10) src_scale = 1.0;
        if (dst_max_X - dst_min_X < 1e-10) dst_scale = 1.0;
        if (dst_max_Y - dst_min_Y < 1e-10) dst_scale = 1.0;

        // 构建系数矩阵A (2n×9)
        const int rows = 2 * numPoints;
        const int cols = 9;
        std::vector<double> A(rows * cols, 0.0);

        for (int i = 0; i < numPoints; ++i) {
            // 应用归一化
            double x = (points[i].x - src_center_x) * src_scale;
            double y = (points[i].y - src_center_y) * src_scale;
            double X = (points[i].X - dst_center_X) * dst_scale;
            double Y = (points[i].Y - dst_center_Y) * dst_scale;

            // X坐标方程 (第1行)
            int idx = 2 * i * cols;
            A[idx++] = x;
            A[idx++] = y;
            A[idx++] = 1;
            A[idx++] = 0;
            A[idx++] = 0;
            A[idx++] = 0;
            A[idx++] = -x * X;
            A[idx++] = -y * X;
            A[idx] = -X;

            // Y坐标方程 (第2行)
            idx = (2 * i + 1) * cols;
            A[idx++] = 0;
            A[idx++] = 0;
            A[idx++] = 0;
            A[idx++] = x;
            A[idx++] = y;
            A[idx++] = 1;
            A[idx++] = -x * Y;
            A[idx++] = -y * Y;
            A[idx] = -Y;
        }

        // 使用SVD求解齐次系统
        std::vector<double> H_vec = solveSVD(A.data(), rows, cols);
        if (H_vec.size() != cols) {
            std::cerr << "错误：SVD求解失败" << std::endl;
            return {};
        }

        // 构造完整的变换矩阵
        double src_T[9] = { 1, 0, -src_center_x, 0, 1, -src_center_y, 0, 0, 1 };
        double src_S[9] = { src_scale, 0, 0, 0, src_scale, 0, 0, 0, 1 };
        double dst_S_inv[9] = { 1.0 / dst_scale, 0, 0, 0, 1.0 / dst_scale, 0, 0, 0, 1 };
        double dst_T_inv[9] = { 1, 0, dst_center_X, 0, 1, dst_center_Y, 0, 0, 1 };

        // 计算中间矩阵：temp1 = src_S * src_T
        double temp1[9];
        matMul(temp1, src_S, src_T, 3, 3, 3);

        // H_normalized
        double H_normalized[9];
        std::copy(H_vec.begin(), H_vec.end(), H_normalized);

        // 计算：temp2 = H_normalized * temp1
        double temp2[9];
        matMul(temp2, H_normalized, temp1, 3, 3, 3);

        // 计算：temp3 = dst_S_inv * temp2
        double temp3[9];
        matMul(temp3, dst_S_inv, temp2, 3, 3, 3);

        // 计算：H_final = dst_T_inv * temp3
        double H_final[9];
        matMul(H_final, dst_T_inv, temp3, 3, 3, 3);

        // 归一化矩阵 (使H[8] = 1)
        if (std::abs(H_final[8]) > 1e-10) {
            double scale = 1.0 / H_final[8];
            for (int i = 0; i < 9; ++i) {
                H_final[i] *= scale;
            }
        }

        return std::vector<double>(H_final, H_final + 9);
    }
    // 应用单应性矩阵预测坐标
 pair<double, double> ImageRegistration::applyHomography(const GCP& point, const std::vector<double>& H) {
        if (H.size() != 9) {
            std::cerr << "错误：无效的单应性矩阵" << std::endl;
            return { 0.0, 0.0 };
        }

        double x = point.x;
        double y = point.y;

        // 计算分母
        double denom = H[6] * x + H[7] * y + H[8];

        // 检查无效变换
        if (std::abs(denom) < 1e-12) {
            return { 0.0, 0.0 };
        }

        // 计算预测坐标
        double X = (H[0] * x + H[1] * y + H[2]) / denom;
        double Y = (H[3] * x + H[4] * y + H[5]) / denom;

        return { X, Y };
    }


 pair<double, double> ImageRegistration::applyHomo(double x,double y, const std::vector<double>& H) {
     if (H.size() != 9) {
         std::cerr << "错误：无效的单应性矩阵" << std::endl;
         return { 0.0, 0.0 };
     }

     // 计算分母
     double denom = H[6] * x + H[7] * y + H[8];

     // 检查无效变换
     if (std::abs(denom) < 1e-12) {
         return { 0.0, 0.0 };
     }

     // 计算预测坐标
     double X = (H[0] * x + H[1] * y + H[2]) / denom;
     double Y = (H[3] * x + H[4] * y + H[5]) / denom;

     return { X, Y };
 }


pair<double,double> ImageRegistration::computeReprojectionError(const GCP& point, const std::vector<double>& H) {
    if (H.empty()) return{0,0};

        auto [predX, predY] = applyHomography(point, H);
        double dx = predX - point.X;
        double dy = predY - point.Y;
        return { dx,dy };
 }

    // 打印单应性矩阵
void ImageRegistration::printHomography(const std::vector<double>& H) {
    if (H.size() != 9) {
        std::cout << "无效矩阵" << std::endl;
        return;
    }

    std::cout << "单应性矩阵:" << std::endl;
    for (int i = 0; i < 3; ++i) {
        std::cout << "[ ";
        for (int j = 0; j < 3; ++j) {
            std::cout << H[i * 3 + j];
            if (j < 2) std::cout << ", ";
        }
        std::cout << " ]" << std::endl;
    }
}

void ImageRegistration::printHomoRMSE(vector<GCP>& points, vector<double> H) {
    if (H.empty()) {
        std::cerr << "单应性矩阵计算失败！" << std::endl;
    }

    // 评估所有控制点的重投影误差
    double totalError = 0.0;
    double maxError = 0.0;

    cout << fixed << setprecision(2);
    std::cout << "[全色影像-单应性矩阵法]" << std::endl;
    cout << "id" << "   " << "dx " << "   " << "dy " << "   " << "rmse " << endl;
    int j = 0;
    for (const auto& pt : points) {
        pair<double, double> er = computeReprojectionError(pt, H);
        double dx = er.first;
        double dy = er.second;
        double error = sqrt(dx * dx + dy * dy);
        totalError += error;
        if (error > maxError) maxError = error;


        //cout << j << "   dx:" << dx << ";  dy:" << dy << ";  rmse:" << error << endl;
        cout << j << "  " << dx << "  " << dy << "  " << error << endl;
        j++;
    }
    double rmse = totalError / points.size();
    cout << "RMSE:" << rmse << endl;
}

// 3x3矩阵求逆 (私有辅助函数)
bool ImageRegistration::invert3x3(const double mat[9], double inv[9]) {
    double det = mat[0] * (mat[4] * mat[8] - mat[5] * mat[7])
        - mat[1] * (mat[3] * mat[8] - mat[5] * mat[6])
        + mat[2] * (mat[3] * mat[7] - mat[4] * mat[6]);

    if (fabs(det) < 1e-12) {
        // 不可逆时返回单位矩阵
        inv[0] = 1; inv[1] = 0; inv[2] = 0;
        inv[3] = 0; inv[4] = 1; inv[5] = 0;
        inv[6] = 0; inv[7] = 0; inv[8] = 1;
        return false;
    }

    double inv_det = 1.0 / det;
    double cof[9];

    // 计算代数余子式矩阵
    cof[0] = (mat[4] * mat[8] - mat[5] * mat[7]);  // C11
    cof[1] = -(mat[3] * mat[8] - mat[5] * mat[6]);  // C12
    cof[2] = (mat[3] * mat[7] - mat[4] * mat[6]);  // C13
    cof[3] = -(mat[1] * mat[8] - mat[2] * mat[7]);  // C21
    cof[4] = (mat[0] * mat[8] - mat[2] * mat[6]);  // C22
    cof[5] = -(mat[0] * mat[7] - mat[1] * mat[6]);  // C23
    cof[6] = (mat[1] * mat[5] - mat[2] * mat[4]);  // C31
    cof[7] = -(mat[0] * mat[5] - mat[2] * mat[3]);  // C32
    cof[8] = (mat[0] * mat[4] - mat[1] * mat[3]);  // C33

    // 伴随矩阵 = 代数余子式矩阵的转置
    inv[0] = cof[0] * inv_det;  // [0][0]
    inv[1] = cof[3] * inv_det;  // [0][1]
    inv[2] = cof[6] * inv_det;  // [0][2]
    inv[3] = cof[1] * inv_det;  // [1][0]
    inv[4] = cof[4] * inv_det;  // [1][1]
    inv[5] = cof[7] * inv_det;  // [1][2]
    inv[6] = cof[2] * inv_det;  // [2][0]
    inv[7] = cof[5] * inv_det;  // [2][1]
    inv[8] = cof[8] * inv_det;  // [2][2]

    return true;
}

// 计算单应性矩阵的逆
std::vector<double> ImageRegistration::invertHomography(const std::vector<double>& H) {
    if (H.size() != 9) {
        std::cerr << "错误：单应性矩阵必须有9个元素" << std::endl;
        return std::vector<double>(9, 0.0);
    }

    double mat[9] = { H[0], H[1], H[2],
                     H[3], H[4], H[5],
                     H[6], H[7], H[8] };
    double inv[9];
    invert3x3(mat, inv);

    return std::vector<double>(inv, inv + 9);
}

// 应用逆变换 (输入目标坐标X,Y)
std::pair<double, double> ImageRegistration::applyHomographyInverse(double X, double Y, const std::vector<double>& H) {
    if (H.size() != 9) {
        std::cerr << "错误：无效的单应性矩阵" << std::endl;
        return { 0.0, 0.0 };
    }

    std::vector<double> H_inv = invertHomography(H);
    return applyHomo(X, Y, H_inv);  // 使用重载函数
}


/*--------------------------------------------重采样--------------------------------------------*/
 //像素坐标到经纬度
void ImageRegistration::pixelToGeo(double u, double v, double geoTransform[], double& lon, double& lat) {
    lon = geoTransform[0] + u * geoTransform[1] + v * geoTransform[2];
    lat = geoTransform[3] + u * geoTransform[4] + v * geoTransform[5];
}

vector<uchar> ImageRegistration::bilinearInterpolate(const Mat& img, double x, double y) {
    int x1 = static_cast<int>(x);
    int y1 = static_cast<int>(y);
    int x2 = x1 + 1;
    int y2 = y1 + 1;

    int channels = img.channels();
    vector<uchar> result(channels, 0);

    if (x1 < 0 || x2 >= img.cols || y1 < 0 || y2 >= img.rows) {
        return result;
    }

    double dx = x - x1;
    double dy = y - y1;

    for (int c = 0; c < channels; ++c) {
        double val = (1 - dx) * (1 - dy) * img.at<uchar>(y1, x1 * channels + c) +
            dx * (1 - dy) * img.at<uchar>(y1, x2 * channels + c) +
            (1 - dx) * dy * img.at<uchar>(y2, x1 * channels + c) +
            dx * dy * img.at<uchar>(y2, x2 * channels + c);
        result[c] = static_cast<uchar>(val);
    }
    return result;
}

//void ImageRegistration::resPolySec(string& inputPath,string &baseMapPath,string& outputPath) {
//    GDALAllRegister();
//
//    GDALDataset* poBaseDS = (GDALDataset*)GDALOpen(baseMapPath.c_str(), GA_ReadOnly);
//    if (!poBaseDS) {
//        cerr << "错误：无法加载底图：" << baseMapPath << endl;
//    }
//
//    bool hasBaseGeoTransform = false;
//    double baseGeoTransform[6] = { 0, 0, 0, 0, 0, 0 }; // 建议初始化数组
//
//
//    if (poBaseDS != nullptr) {
//        if (poBaseDS->GetGeoTransform(baseGeoTransform) == CE_None) {
//            hasBaseGeoTransform = true;
//        }
//    }
//    hasBaseGeoTransform = (poBaseDS->GetGeoTransform(baseGeoTransform) == CE_None);
//    if (!hasBaseGeoTransform) {
//        cerr << "警告：底图没有地理变换信息，使用默认值" << endl;
//        baseGeoTransform[0] = 0.0;
//        baseGeoTransform[1] = 0.0001;
//        baseGeoTransform[2] = 0.0;
//        baseGeoTransform[3] = 0.0;
//        baseGeoTransform[4] = 0.0;
//        baseGeoTransform[5] = -0.0001;
//    }
//    const char* pszBaseProjection = poBaseDS->GetProjectionRef();
//    string baseProjection = pszBaseProjection ? pszBaseProjection : "EPSG:4326";
//
//    int baseWidth = poBaseDS->GetRasterXSize();
//    int baseHeight = poBaseDS->GetRasterYSize();
//
//    cout << "底图尺寸： " << baseWidth << " x " << baseHeight << " 像素" << endl;
//    cout << "底图地理变换： [" << baseGeoTransform[0] << ", " << baseGeoTransform[1] << ", "
//        << baseGeoTransform[2] << ", " << baseGeoTransform[3] << ", " << baseGeoTransform[4] << ", "
//        << baseGeoTransform[5] << "]" << endl;
//    cout << "底图投影： " << baseProjection << endl;
//
//    GDALDataset* poSrcDS = (GDALDataset*)GDALOpen(inputPath.c_str(), GA_ReadOnly);
//    if (!poSrcDS) {
//        cerr << "错误：无法加载输入影像：" << inputPath << endl;
//        GDALClose(poBaseDS);
//    }
//
//    // 获取输入影像波段数
//    int nBands = poSrcDS->GetRasterCount();
//    cout << "输入影像波段数： " << nBands << endl;
//
//    // 使用 GDAL 读取影像数据到 OpenCV Mat
//    int width = poSrcDS->GetRasterXSize();
//    int height = poSrcDS->GetRasterYSize();
//    Mat src(height, width, CV_8UC(nBands));
//    for (int band = 1; band <= nBands; ++band) {
//        GDALRasterBand* pBand = poSrcDS->GetRasterBand(band);
//        pBand->RasterIO(GF_Read, 0, 0, width, height,
//            src.data + (band - 1), width, height, GDT_Byte, nBands, width * nBands);
//    }
//
//    // 调试：输出样本像素值
//    cout << "样本像素 (0,0)： ";
//    for (int c = 0; c < nBands; ++c) {
//        cout << (int)src.at<uchar>(0, c) << " ";
//    }
//    cout << endl;
//
//    vector<pair<double, double>> corners = { 4,{0,0} };
//    corners[0]=polynomialSecondTransform(0, 0);
//    corners[1] = polynomialSecondTransform(width - 1, 0);
//    corners[2] = polynomialSecondTransform(0, height - 1);
//    corners[3] = polynomialSecondTransform(width - 1, height - 1);
//
//    double cornersLon[4], cornersLat[4];
//    for (int i = 0; i < 4; ++i) {
//        pixelToGeo(corners[i].first, corners[i].second, baseGeoTransform, cornersLon[i], cornersLat[i]);
//    }
//
//    // 使用所有角点计算经纬度范围
//    double lon_min = cornersLon[0], lon_max = cornersLon[0];
//    double lat_min = cornersLat[0], lat_max = cornersLat[0];
//    for (int i = 1; i < 4; ++i) {
//        lon_min = min(lon_min, cornersLon[i]);
//        lon_max = max(lon_max, cornersLon[i]);
//        lat_min = min(lat_min, cornersLat[i]);
//        lat_max = max(lat_max, cornersLat[i]);
//    }
//
//    double pixelWidth = baseGeoTransform[1];
//    double pixelHeight = abs(baseGeoTransform[5]);
//    int outWidth = static_cast<int>(ceil((lon_max - lon_min) / pixelWidth));
//    int outHeight = static_cast<int>(ceil((lat_max - lat_min) / pixelHeight));
//
//    outWidth = max(1, min(outWidth, baseWidth * 2));
//    outHeight = max(1, min(outHeight, baseHeight * 2));
//
//    cout << "输出影像尺寸： " << outWidth << " x " << outHeight << " 像素" << endl;
//    cout << "输出经度范围： [" << lon_min << ", " << lon_max << "]" << endl;
//    cout << "输出纬度范围： [" << lat_min << ", " << lat_max << "]" << endl;
//    cout << "输出影像波段数： " << nBands << endl;
//
//    Mat dst(outHeight, outWidth, CV_8UC(nBands), Scalar(0));
//
//    for (int j = 0; j < outHeight; ++j) {
//        for (int i = 0; i < outWidth; ++i) {
//            double lon = lon_min + i * pixelWidth;
//            double lat = lat_max - j * pixelHeight;
//
//            double u = (lon - baseGeoTransform[0]) / baseGeoTransform[1];
//            double v = (lat - baseGeoTransform[3]) / baseGeoTransform[5];
//
//            pair<double, double> xy;
//            xy = polySecInvTrans(u, v, 1e-8, 100);
//
//            if (xy.first >= 0 && xy.first < width - 1 && xy.second >= 0 && xy.second < height - 1) {
//                vector<uchar> pixel = bilinearInterpolate(src, xy.first, xy.second);
//                for (int c = 0; c < nBands; ++c) {
//                    dst.at<uchar>(j, i * nBands + c) = pixel[c];
//                }
//            }
//        }
//    }
//
//    GDALDriver* poDriver = GetGDALDriverManager()->GetDriverByName("GTiff");
//    if (!poDriver) {
//        cerr << "错误：GTiff 驱动不可用" << endl;
//        GDALClose(poSrcDS);
//        GDALClose(poBaseDS);
//    }
//
//    GDALDataset* poDstDS = poDriver->Create(outputPath.c_str(), outWidth, outHeight, nBands, GDT_Byte, nullptr);
//    if (!poDstDS) {
//        cerr << "错误：无法创建输出影像：" << outputPath << endl;
//        GDALClose(poSrcDS);
//        GDALClose(poBaseDS);
//    }
//
//    for (int band = 1; band <= nBands; ++band) {
//        poDstDS->GetRasterBand(band)->RasterIO(GF_Write, 0, 0, outWidth, outHeight,
//            dst.data + (band - 1), outWidth, outHeight, GDT_Byte, nBands, outWidth * nBands);
//        // 复制波段元数据
//        GDALRasterBand* srcBand = poSrcDS->GetRasterBand(band);
//        char** papszMetadata = srcBand->GetMetadata();
//        if (papszMetadata) {
//            poDstDS->GetRasterBand(band)->SetMetadata(papszMetadata);
//        }
//    }
//
//    double outGeoTransform[6] = { lon_min, pixelWidth, 0.0, lat_max, 0.0, -pixelHeight };
//    poDstDS->SetGeoTransform(outGeoTransform);
//    poDstDS->SetProjection(baseProjection.c_str());
//
//    GDALClose(poSrcDS);
//    GDALClose(poBaseDS);
//    GDALClose(poDstDS);
//
//    cout << "几何校正完成。输出保存至： " << outputPath << endl;
//    cout << "输出地理变换： [" << outGeoTransform[0] << ", " << outGeoTransform[1] << ", "
//        << outGeoTransform[2] << ", " << outGeoTransform[3] << ", " << outGeoTransform[4] << ", "
//        << outGeoTransform[5] << "]" << endl;
//    cout << "输出投影： " << baseProjection << endl;
//}

void ImageRegistration::resamplePoly(string& inputPath, string& baseMapPath, string& outputPath,int n) {
    GDALAllRegister();

    GDALDataset* poBaseDS = (GDALDataset*)GDALOpen(baseMapPath.c_str(), GA_ReadOnly);
    if (!poBaseDS) {
        cerr << "错误：无法加载底图：" << baseMapPath << endl;
    }

    bool hasBaseGeoTransform = false;
    double baseGeoTransform[6] = { 0, 0, 0, 0, 0, 0 }; // 建议初始化数组


    if (poBaseDS != nullptr) {
        if (poBaseDS->GetGeoTransform(baseGeoTransform) == CE_None) {
            hasBaseGeoTransform = true;
        }
    }
    hasBaseGeoTransform = (poBaseDS->GetGeoTransform(baseGeoTransform) == CE_None);
    if (!hasBaseGeoTransform) {
        cerr << "警告：底图没有地理变换信息，使用默认值" << endl;
        baseGeoTransform[0] = 0.0;
        baseGeoTransform[1] = 0.0001;
        baseGeoTransform[2] = 0.0;
        baseGeoTransform[3] = 0.0;
        baseGeoTransform[4] = 0.0;
        baseGeoTransform[5] = -0.0001;
    }
    const char* pszBaseProjection = poBaseDS->GetProjectionRef();
    string baseProjection = pszBaseProjection ? pszBaseProjection : "EPSG:4326";

    int baseWidth = poBaseDS->GetRasterXSize();
    int baseHeight = poBaseDS->GetRasterYSize();

    cout << "底图尺寸： " << baseWidth << " x " << baseHeight << " 像素" << endl;
    cout << "底图地理变换： [" << baseGeoTransform[0] << ", " << baseGeoTransform[1] << ", "
        << baseGeoTransform[2] << ", " << baseGeoTransform[3] << ", " << baseGeoTransform[4] << ", "
        << baseGeoTransform[5] << "]" << endl;
    cout << "底图投影： " << baseProjection << endl;

    GDALDataset* poSrcDS = (GDALDataset*)GDALOpen(inputPath.c_str(), GA_ReadOnly);
    if (!poSrcDS) {
        cerr << "错误：无法加载输入影像：" << inputPath << endl;
        GDALClose(poBaseDS);
    }

    // 获取输入影像波段数
    int nBands = poSrcDS->GetRasterCount();
    cout << "输入影像波段数： " << nBands << endl;

    // 使用 GDAL 读取影像数据到 OpenCV Mat
    int width = poSrcDS->GetRasterXSize();
    int height = poSrcDS->GetRasterYSize();
    Mat src(height, width, CV_8UC(nBands));
    for (int band = 1; band <= nBands; ++band) {
        GDALRasterBand* pBand = poSrcDS->GetRasterBand(band);
        pBand->RasterIO(GF_Read, 0, 0, width, height,
            src.data + (band - 1), width, height, GDT_Byte, nBands, width * nBands);
    }

    // 调试：输出样本像素值
    cout << "样本像素 (0,0)： ";
    for (int c = 0; c < nBands; ++c) {
        cout << (int)src.at<uchar>(0, c) << " ";
    }
    cout << endl;

    vector<pair<double, double>> corners = { 4,{0,0} };
    if (n == 1) {
        //仿射变换
        corners[0] = applyAffTrans(0, 0);
        corners[1] = applyAffTrans(width - 1, 0);
        corners[2] = applyAffTrans(0, height - 1);
        corners[3] = applyAffTrans(width - 1, height - 1);
    }
    else if (n == 2) {
        //二阶多项式
        corners[0] = polynomialSecondTransform(0, 0);
        corners[1] = polynomialSecondTransform(width - 1, 0);
        corners[2] = polynomialSecondTransform(0, height - 1);
        corners[3] = polynomialSecondTransform(width - 1, height - 1);
    }

    double cornersLon[4], cornersLat[4];
    for (int i = 0; i < 4; ++i) {
        pixelToGeo(corners[i].first, corners[i].second, baseGeoTransform, cornersLon[i], cornersLat[i]);
    }

    // 使用所有角点计算经纬度范围
    double lon_min = cornersLon[0], lon_max = cornersLon[0];
    double lat_min = cornersLat[0], lat_max = cornersLat[0];
    for (int i = 1; i < 4; ++i) {
        lon_min = min(lon_min, cornersLon[i]);
        lon_max = max(lon_max, cornersLon[i]);
        lat_min = min(lat_min, cornersLat[i]);
        lat_max = max(lat_max, cornersLat[i]);
    }

    double pixelWidth = baseGeoTransform[1];
    double pixelHeight = abs(baseGeoTransform[5]);
    int outWidth = static_cast<int>(ceil((lon_max - lon_min) / pixelWidth));
    int outHeight = static_cast<int>(ceil((lat_max - lat_min) / pixelHeight));

    outWidth = max(1, min(outWidth, baseWidth * 2));
    outHeight = max(1, min(outHeight, baseHeight * 2));

    cout << "输出影像尺寸： " << outWidth << " x " << outHeight << " 像素" << endl;
    cout << "输出经度范围： [" << lon_min << ", " << lon_max << "]" << endl;
    cout << "输出纬度范围： [" << lat_min << ", " << lat_max << "]" << endl;
    cout << "输出影像波段数： " << nBands << endl;

    Mat dst(outHeight, outWidth, CV_8UC(nBands), Scalar(0));

    for (int j = 0; j < outHeight; ++j) {
        for (int i = 0; i < outWidth; ++i) {
            double lon = lon_min + i * pixelWidth;
            double lat = lat_max - j * pixelHeight;

            double u = (lon - baseGeoTransform[0]) / baseGeoTransform[1];
            double v = (lat - baseGeoTransform[3]) / baseGeoTransform[5];

            pair<double, double> xy;
            if (n == 1) {
                //仿射
                xy = applyAffInvTrans(u, v);
            }
            else if (n == 2) {
                xy = polySecInvTrans(u, v, 1e-8, 100);
            }
            

            if (xy.first >= 0 && xy.first < width - 1 && xy.second >= 0 && xy.second < height - 1) {
                vector<uchar> pixel = bilinearInterpolate(src, xy.first, xy.second);
                for (int c = 0; c < nBands; ++c) {
                    dst.at<uchar>(j, i * nBands + c) = pixel[c];
                }
            }
        }
    }

    GDALDriver* poDriver = GetGDALDriverManager()->GetDriverByName("GTiff");
    if (!poDriver) {
        cerr << "错误：GTiff 驱动不可用" << endl;
        GDALClose(poSrcDS);
        GDALClose(poBaseDS);
    }

    GDALDataset* poDstDS = poDriver->Create(outputPath.c_str(), outWidth, outHeight, nBands, GDT_Byte, nullptr);
    if (!poDstDS) {
        cerr << "错误：无法创建输出影像：" << outputPath << endl;
        GDALClose(poSrcDS);
        GDALClose(poBaseDS);
    }

    for (int band = 1; band <= nBands; ++band) {
        poDstDS->GetRasterBand(band)->RasterIO(GF_Write, 0, 0, outWidth, outHeight,
            dst.data + (band - 1), outWidth, outHeight, GDT_Byte, nBands, outWidth * nBands);
        // 复制波段元数据
        GDALRasterBand* srcBand = poSrcDS->GetRasterBand(band);
        char** papszMetadata = srcBand->GetMetadata();
        if (papszMetadata) {
            poDstDS->GetRasterBand(band)->SetMetadata(papszMetadata);
        }
    }

    double outGeoTransform[6] = { lon_min, pixelWidth, 0.0, lat_max, 0.0, -pixelHeight };
    poDstDS->SetGeoTransform(outGeoTransform);
    poDstDS->SetProjection(baseProjection.c_str());

    GDALClose(poSrcDS);
    GDALClose(poBaseDS);
    GDALClose(poDstDS);

    cout << "几何校正完成。输出保存至： " << outputPath << endl;
    cout << "输出地理变换： [" << outGeoTransform[0] << ", " << outGeoTransform[1] << ", "
        << outGeoTransform[2] << ", " << outGeoTransform[3] << ", " << outGeoTransform[4] << ", "
        << outGeoTransform[5] << "]" << endl;
    cout << "输出投影： " << baseProjection << endl;
}



pair<double, double> ImageRegistration::polySecInvTrans(//二阶多项式逆变换，为后续采用反解法赋值做准备
    double X, double Y, double tol, int max_iter) const
{
    // 初始估计
    double x = 0, y = 0;

    //cout << "(" << X << "," << Y << ")" << "-->";

    for (int iter = 0; iter < max_iter; iter++) {
        // 计算当前坐标的正变换值
        auto [FX, FY] = polynomialSecondTransform(x, y);

        // 计算误差
        double dx = FX - X;
        double dy = FY - Y;
        double error = sqrt(dx * dx + dy * dy);

        // 收敛检查
        if (error < tol) {
            //cout << "(" << x << "," << y << ")";
            //cout << "dx:" << dx << "  dy:" << dy << endl;
            return { x, y };
        }

        // 计算雅可比矩阵
        double J11 = a[1] + 2 * a[3] * x + a[4] * y;
        double J12 = a[2] + a[4] * x + 2 * a[5] * y;
        double J21 = b[1] + 2 * b[3] * x + b[4] * y;
        double J22 = b[2] + b[4] * x + 2 * b[5] * y;

        // 雅可比行列式
        double det = J11 * J22 - J12 * J21;

        // 避免除以零
        if (std::abs(det) < 1e-15) {
            det = (det < 0) ? -1e-15 : 1e-15;
        }

        // 牛顿迭代更新
        double delta_x = (J22 * dx - J12 * dy) / det;
        double delta_y = (-J21 * dx + J11 * dy) / det;

        x -= delta_x;
        y -= delta_y;
    }

    return { x, y };
}

void ImageRegistration::resampleHomo(string& inputPath, string& baseMapPath, string& outputPath, vector<double>& H) {
    GDALAllRegister();

    GDALDataset* poBaseDS = (GDALDataset*)GDALOpen(baseMapPath.c_str(), GA_ReadOnly);
    if (!poBaseDS) {
        cerr << "错误：无法加载底图：" << baseMapPath << endl;
    }

    bool hasBaseGeoTransform = false;
    double baseGeoTransform[6] = { 0, 0, 0, 0, 0, 0 }; // 建议初始化数组


    if (poBaseDS != nullptr) {
        if (poBaseDS->GetGeoTransform(baseGeoTransform) == CE_None) {
            hasBaseGeoTransform = true;
        }
    }
    hasBaseGeoTransform = (poBaseDS->GetGeoTransform(baseGeoTransform) == CE_None);
    if (!hasBaseGeoTransform) {
        cerr << "警告：底图没有地理变换信息，使用默认值" << endl;
        baseGeoTransform[0] = 0.0;
        baseGeoTransform[1] = 0.0001;
        baseGeoTransform[2] = 0.0;
        baseGeoTransform[3] = 0.0;
        baseGeoTransform[4] = 0.0;
        baseGeoTransform[5] = -0.0001;
    }
    const char* pszBaseProjection = poBaseDS->GetProjectionRef();
    string baseProjection = pszBaseProjection ? pszBaseProjection : "EPSG:4326";

    int baseWidth = poBaseDS->GetRasterXSize();
    int baseHeight = poBaseDS->GetRasterYSize();

    cout << "底图尺寸： " << baseWidth << " x " << baseHeight << " 像素" << endl;
    cout << "底图地理变换： [" << baseGeoTransform[0] << ", " << baseGeoTransform[1] << ", "
        << baseGeoTransform[2] << ", " << baseGeoTransform[3] << ", " << baseGeoTransform[4] << ", "
        << baseGeoTransform[5] << "]" << endl;
    cout << "底图投影： " << baseProjection << endl;

    GDALDataset* poSrcDS = (GDALDataset*)GDALOpen(inputPath.c_str(), GA_ReadOnly);
    if (!poSrcDS) {
        cerr << "错误：无法加载输入影像：" << inputPath << endl;
        GDALClose(poBaseDS);
    }

    // 获取输入影像波段数
    int nBands = poSrcDS->GetRasterCount();
    cout << "输入影像波段数： " << nBands << endl;

    // 使用 GDAL 读取影像数据到 OpenCV Mat
    int width = poSrcDS->GetRasterXSize();
    int height = poSrcDS->GetRasterYSize();
    Mat src(height, width, CV_8UC(nBands));
    for (int band = 1; band <= nBands; ++band) {
        GDALRasterBand* pBand = poSrcDS->GetRasterBand(band);
        pBand->RasterIO(GF_Read, 0, 0, width, height,
            src.data + (band - 1), width, height, GDT_Byte, nBands, width * nBands);
    }

    // 调试：输出样本像素值
    cout << "样本像素 (0,0)： ";
    for (int c = 0; c < nBands; ++c) {
        cout << (int)src.at<uchar>(0, c) << " ";
    }
    cout << endl;

    vector<pair<double, double>> corners = { 4,{0,0} };
    corners[0] = applyHomo(0, 0, H);
    corners[1] = applyHomo(width - 1, 0, H);
    corners[2] = applyHomo(0, height - 1, H);
    corners[3] = applyHomo(width - 1, height - 1, H);


    double cornersLon[4], cornersLat[4];
    for (int i = 0; i < 4; ++i) {
        pixelToGeo(corners[i].first, corners[i].second, baseGeoTransform, cornersLon[i], cornersLat[i]);
    }

    // 使用所有角点计算经纬度范围
    double lon_min = cornersLon[0], lon_max = cornersLon[0];
    double lat_min = cornersLat[0], lat_max = cornersLat[0];
    for (int i = 1; i < 4; ++i) {
        lon_min = min(lon_min, cornersLon[i]);
        lon_max = max(lon_max, cornersLon[i]);
        lat_min = min(lat_min, cornersLat[i]);
        lat_max = max(lat_max, cornersLat[i]);
    }

    double pixelWidth = baseGeoTransform[1];
    double pixelHeight = abs(baseGeoTransform[5]);
    int outWidth = static_cast<int>(ceil((lon_max - lon_min) / pixelWidth));
    int outHeight = static_cast<int>(ceil((lat_max - lat_min) / pixelHeight));

    outWidth = max(1, min(outWidth, baseWidth * 2));
    outHeight = max(1, min(outHeight, baseHeight * 2));

    cout << "输出影像尺寸： " << outWidth << " x " << outHeight << " 像素" << endl;
    cout << "输出经度范围： [" << lon_min << ", " << lon_max << "]" << endl;
    cout << "输出纬度范围： [" << lat_min << ", " << lat_max << "]" << endl;
    cout << "输出影像波段数： " << nBands << endl;

    Mat dst(outHeight, outWidth, CV_8UC(nBands), Scalar(0));

    for (int j = 0; j < outHeight; ++j) {
        for (int i = 0; i < outWidth; ++i) {
            double lon = lon_min + i * pixelWidth;
            double lat = lat_max - j * pixelHeight;

            double u = (lon - baseGeoTransform[0]) / baseGeoTransform[1];
            double v = (lat - baseGeoTransform[3]) / baseGeoTransform[5];

            pair<double, double> xy;
            xy = applyHomographyInverse(u, v, H);


            if (xy.first >= 0 && xy.first < width - 1 && xy.second >= 0 && xy.second < height - 1) {
                vector<uchar> pixel = bilinearInterpolate(src, xy.first, xy.second);
                for (int c = 0; c < nBands; ++c) {
                    dst.at<uchar>(j, i * nBands + c) = pixel[c];
                }
            }
        }
    }

    GDALDriver* poDriver = GetGDALDriverManager()->GetDriverByName("GTiff");
    if (!poDriver) {
        cerr << "错误：GTiff 驱动不可用" << endl;
        GDALClose(poSrcDS);
        GDALClose(poBaseDS);
    }

    GDALDataset* poDstDS = poDriver->Create(outputPath.c_str(), outWidth, outHeight, nBands, GDT_Byte, nullptr);
    if (!poDstDS) {
        cerr << "错误：无法创建输出影像：" << outputPath << endl;
        GDALClose(poSrcDS);
        GDALClose(poBaseDS);
    }

    for (int band = 1; band <= nBands; ++band) {
        poDstDS->GetRasterBand(band)->RasterIO(GF_Write, 0, 0, outWidth, outHeight,
            dst.data + (band - 1), outWidth, outHeight, GDT_Byte, nBands, outWidth * nBands);
        // 复制波段元数据
        GDALRasterBand* srcBand = poSrcDS->GetRasterBand(band);
        char** papszMetadata = srcBand->GetMetadata();
        if (papszMetadata) {
            poDstDS->GetRasterBand(band)->SetMetadata(papszMetadata);
        }
    }

    double outGeoTransform[6] = { lon_min, pixelWidth, 0.0, lat_max, 0.0, -pixelHeight };
    poDstDS->SetGeoTransform(outGeoTransform);
    poDstDS->SetProjection(baseProjection.c_str());

    GDALClose(poSrcDS);
    GDALClose(poBaseDS);
    GDALClose(poDstDS);

    cout << "几何校正完成。输出保存至： " << outputPath << endl;
    cout << "输出地理变换： [" << outGeoTransform[0] << ", " << outGeoTransform[1] << ", "
        << outGeoTransform[2] << ", " << outGeoTransform[3] << ", " << outGeoTransform[4] << ", "
        << outGeoTransform[5] << "]" << endl;
    cout << "输出投影： " << baseProjection << endl;
}