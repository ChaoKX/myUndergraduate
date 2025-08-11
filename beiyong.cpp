//
//void fitInverse();
//pair<double, double>inverseTransform(double X, double Y) const;
//
//Vec3b inter_linear(double col, double row, const Mat& img) const;
//// Mat warpImage(const Mat& src_img, const Mat& ref_img) const;
//
//Mat computeHomography(const Mat& src_img, const Mat& ref_img);
//void warpImage(const std::string& src_path, const std::string& ref_path, const std::string& out_path) const;
//
//
//
//void ImageRegister::fit0() {
//    const int n = gcps.size();
//    double A[6][6] = { 0 };
//    double Bx[6] = { 0 }, By[6] = { 0 };
//
//    for (const auto& pt : gcps) {
//        double xi = pt.x, yi = pt.y;
//        double terms[6] = { 1, xi, yi, xi * xi, xi * yi, yi * yi };
//
//        for (int i = 0; i < 6; ++i) {
//            Bx[i] += terms[i] * pt.X;
//            By[i] += terms[i] * pt.Y;
//            for (int j = 0; j < 6; ++j) {
//                A[i][j] += terms[i] * terms[j];
//            }
//        }
//    }
//
//    // 高斯消元求解
//    auto solve = [](double A[6][6], double B[6], vector<double>& coeff) {
//        int n = 6;
//        double A_copy[6][6];
//        double B_copy[6];
//        memcpy(A_copy, A, sizeof(A_copy));
//        memcpy(B_copy, B, sizeof(B_copy));
//        
//        for (int i = 0; i < n; ++i) {
//            // 主元归一
//            double pivot = A[i][i];
//            for (int j = 0; j < n; ++j) A[i][j] /= pivot;
//            B[i] /= pivot;
//
//            // 消元
//            for (int k = 0; k < n; ++k) {
//                if (k == i) continue;
//                double factor = A[k][i];
//                for (int j = 0; j < n; ++j)
//                    A[k][j] -= factor * A[i][j];
//                B[k] -= factor * B[i];
//            }
//        }
//        coeff.resize(n);
//        for (int i = 0; i < n; ++i)
//            coeff[i] = B[i];
//        };
//
//    solve(A, Bx, a);
//    solve(A, By, b);
//}
//
//void ImageRegister::fitInverse() {
//    vector<GCP> inv_gcps = gcps;
//    // 交换x,y和X,Y
//    for (auto& p : inv_gcps) {
//        swap(p.x, p.X);
//        swap(p.y, p.Y);
//    }
//
//    ImageRegister inv_register(inv_gcps);
//    inv_register.fit();
//
//    // 保存逆变换系数
//    a_inv = inv_register.a;
//    b_inv = inv_register.b;
//}
//
//pair<double, double> ImageRegister::inverseTransform(double X, double Y) const {
//    double terms[6] = { 1, X, Y, X * X, X * Y, Y * Y };
//    double x = 0.0, y = 0.0;
//
//    for (int i = 0; i < 6; ++i) {
//        x += a_inv[i] * terms[i];
//        y += b_inv[i] * terms[i];
//    }
//
//    return { x, y };
//}
//
//// 双线性插值
//Vec3b ImageRegister::inter_linear(double col, double row, const Mat& img) const {
//    // 边界检查
//    if (col < 0 || col > img.cols - 1 || row < 0 || row > img.rows - 1) {
//        return Vec3b(0, 0, 0);
//    }
//
//    int x0 = static_cast<int>(col);
//    int y0 = static_cast<int>(row);
//    int x1 = min(x0 + 1, img.cols - 1);
//    int y1 = min(y0 + 1, img.rows - 1);
//
//    double dx = col - x0;
//    double dy = row - y0;
//
//    // 计算四个角点的权重
//    double w00 = (1.0 - dx) * (1.0 - dy);
//    double w10 = dx * (1.0 - dy);
//    double w01 = (1.0 - dx) * dy;
//    double w11 = dx * dy;
//
//    // 获取四个角点的像素值
//    Vec3b p00 = img.at<Vec3b>(y0, x0);
//    Vec3b p10 = img.at<Vec3b>(y0, x1);
//    Vec3b p01 = img.at<Vec3b>(y1, x0);
//    Vec3b p11 = img.at<Vec3b>(y1, x1);
//
//    // 双线性插值计算
//    Vec3b result;
//    for (int i = 0; i < 3; i++) {
//        double value = w00 * p00[i] + w10 * p10[i] + w01 * p01[i] + w11 * p11[i];
//        result[i] = static_cast<uchar>(saturate_cast<uchar>(value));
//    }
//    return result;
//}
//
//Vec3b ImageRegister::inter_linear(double col, double row, const Mat& img) const {
//    // 边界检查：当坐标超出源图像范围时返回黑色
//    if (col < 0 || col >= img.cols || row < 0 || row >= img.rows) {
//        return Vec3b(0, 0, 0);
//    }
//
//    int x0 = static_cast<int>(col);
//    int y0 = static_cast<int>(row);
//
//    // 确保不越界
//    int x1 = min(x0 + 1, img.cols - 1);
//    int y1 = min(y0 + 1, img.rows - 1);
//
//    // 防止除零错误：当x0等于img.cols-1或y0等于img.rows-1时
//    double dx = 0.0;
//    double dy = 0.0;
//    if (x0 < img.cols - 1) dx = col - x0;
//    if (y0 < img.rows - 1) dy = row - y0;
//
//    // 计算权重
//    double w00 = (1.0 - dx) * (1.0 - dy);
//    double w10 = dx * (1.0 - dy);
//    double w01 = (1.0 - dx) * dy;
//    double w11 = dx * dy;
//
//    // 获取四个角点的像素值
//    Vec3b p00 = img.at<Vec3b>(y0, x0);
//    Vec3b p10 = img.at<Vec3b>(y0, x1);
//    Vec3b p01 = img.at<Vec3b>(y1, x0);
//    Vec3b p11 = img.at<Vec3b>(y1, x1);
//
//    // 双线性插值计算
//    Vec3b result;
//    for (int i = 0; i < 3; i++) {
//        double value = w00 * p00[i] + w10 * p10[i] + w01 * p01[i] + w11 * p11[i];
//
//        // 确保值在0-255范围内
//        result[i] = static_cast<uchar>(std::clamp(value, 0.0, 255.0));
//    }
//    return result;
//}
//
//
// 影像重采样
//Mat ImageRegister::warpImage(const Mat& src_img, const Mat& ref_img) const {
//    // 创建目标图像，大小与参考图像相同
//    Mat dst_img(ref_img.size(), src_img.type());
//
//    // 遍历目标图像的每个像素
//    for (int r = 0; r < dst_img.rows; r++) {
//        for (int c = 0; c < dst_img.cols; c++) {
//            // 获取参考影像坐标(X, Y) = (c, r)
//            // 计算对应的原始影像坐标(x, y)
//            auto [x_src, y_src] = inverseTransform(c, r);
//
//            // 双线性插值获取像素值
//            dst_img.at<Vec3b>(r, c) = inter_linear(x_src, y_src, src_img);
//        }
//    }
//    return dst_img;
//}
// 
// 
//void ImageRegister::warpImage(const std::string& src_path,
//    const std::string& ref_path,
//    const std::string& out_path) const {
//    Mat src_img = imread(src_path, IMREAD_COLOR);
//    if (src_img.empty()) {
//        throw std::runtime_error("无法读取源图像: " + src_path);
//    }
//
//    Mat ref_img = imread(ref_path, IMREAD_COLOR);
//    if (ref_img.empty()) {
//        throw std::runtime_error("无法读取参考图像: " + ref_path);
//    }
//
//    // 创建目标图像，大小与参考图像相同
//    Mat dst_img(ref_img.size(), src_img.type());
//
//    // 遍历目标图像的每个像素
//    for (int r = 0; r < dst_img.rows; r++) {
//        for (int c = 0; c < dst_img.cols; c++) {
//            try {
//                auto [x_src, y_src] = inverseTransform(c, r);
//                dst_img.at<Vec3b>(r, c) = inter_linear(x_src, y_src, src_img);
//            }
//            catch (const std::exception& e) {
//                std::cerr << "处理像素(" << r << "," << c << ")时出错: "
//                    << e.what() << std::endl;
//                dst_img.at<Vec3b>(r, c) = Vec3b(0, 0, 255); // 标记错误像素为红色
//            }
//        }
//    }
//
//    if (!imwrite(out_path, dst_img)) {
//        throw std::runtime_error("无法保存输出图像: " + out_path
//            // + " 错误: " + strerror_s(errno)
//        );
//    }
//}
//
//void ImageRegister::warpImage(const std::string& src_path,
//    const std::string& ref_path,
//    const std::string& out_path) const {
//    Mat src_img = imread(src_path, IMREAD_COLOR);
//    Mat ref_img = imread(ref_path, IMREAD_COLOR);
//    
//    // 创建目标图像，大小与参考图像相同
//    Mat dst_img(ref_img.size(), src_img.type());
//
//    // 遍历目标图像的每个像素
//    for (int r = 0; r < dst_img.rows; r++) {
//        for (int c = 0; c < dst_img.cols; c++) {
//            // 获取参考影像坐标(X, Y) = (c, r)
//            // 计算对应的原始影像坐标(x, y)
//            auto [x_src, y_src] = inverseTransform(c, r);
//
//            // 双线性插值获取像素值
//            dst_img.at<Vec3b>(r, c) = inter_linear(x_src, y_src, src_img);
//        }
//    }
//
//        if (!imwrite(out_path, dst_img)) {
//        throw std::runtime_error("无法保存输出图像: " + out_path);
//    }
//}
//
// 新增辅助函数：计算单应性矩阵
//Mat ImageRegister::computeHomography(const Mat& src_img, const Mat& ref_img) {
//     使用ORB特征进行匹配
//    Ptr<Feature2D> orb = ORB::create();
//    std::vector<KeyPoint> keypoints1, keypoints2;
//    Mat descriptors1, descriptors2;
//    orb->detectAndCompute(src_img, noArray(), keypoints1, descriptors1);
//    orb->detectAndCompute(ref_img, noArray(), keypoints2, descriptors2);
//
//     特征匹配
//    Ptr<DescriptorMatcher> matcher = DescriptorMatcher::create("BruteForce-Hamming");
//    std::vector<std::vector<DMatch>> knnMatches;
//    matcher->knnMatch(descriptors1, descriptors2, knnMatches, 2);
//
//     筛选匹配点 (Lowe's ratio test)
//    std::vector<DMatch> goodMatches;
//    std::vector<Point2f> srcPoints, refPoints;
//    for (size_t i = 0; i < knnMatches.size(); i++) {
//        if (knnMatches[i][0].distance < 0.75 * knnMatches[i][1].distance) {
//            goodMatches.push_back(knnMatches[i][0]);
//            srcPoints.push_back(keypoints1[knnMatches[i][0].queryIdx].pt);
//            refPoints.push_back(keypoints2[knnMatches[i][0].trainIdx].pt);
//        }
//    }
//
//     计算单应性矩阵 (使用RANSAC去除异常值)
//    if (srcPoints.size() >= 4) {
//        return findHomography(srcPoints, refPoints, RANSAC, 3);
//    }
//    else {
//        return Mat(); // 返回空矩阵表示失败
//    }
//}
//
// 修改后的函数
////void ImageRegister::warpImage(const std::string& src_path,
////    const std::string& ref_path,
////    const std::string& out_path) const {
//     读取输入图像
//    Mat src_img = imread(src_path, IMREAD_COLOR);
//    Mat ref_img = imread(ref_path, IMREAD_COLOR);
//    if (src_img.empty() || ref_img.empty()) {
//        throw std::runtime_error("无法读取输入图像");
//    }
//
//     计算配准参数 (单应性矩阵)
//    Mat H = computeHomography(src_img, ref_img);
//    if (H.empty()) {
//        throw std::runtime_error("特征匹配失败，无法计算变换矩阵");
//    }
//
//     创建目标图像
//    Mat dst_img(ref_img.size(), src_img.type());
//
//     使用单应性矩阵进行逆变换
//    for (int r = 0; r < dst_img.rows; r++) {
//        for (int c = 0; c < dst_img.cols; c++) {
//             计算原始影像坐标 (应用单应性逆变换)
//            double denominator = H.at<double>(2, 0) * c + H.at<double>(2, 1) * r + H.at<double>(2, 2);
//            double x_src = (H.at<double>(0, 0) * c + H.at<double>(0, 1) * r + H.at<double>(0, 2)) / denominator;
//            double y_src = (H.at<double>(1, 0) * c + H.at<double>(1, 1) * r + H.at<double>(1, 2)) / denominator;
//
//             双线性插值
//            if (x_src >= 0 && x_src < src_img.cols - 1 &&
//                y_src >= 0 && y_src < src_img.rows - 1) {
//                dst_img.at<Vec3b>(r, c) = inter_linear(x_src, y_src, src_img);
//            }
//            else {
//                dst_img.at<Vec3b>(r, c) = Vec3b(0, 0, 0); // 越界像素设为黑色
//            }
//        }
//    }
//
//     保存配准结果
//    if (!imwrite(out_path, dst_img)) {
//        throw std::runtime_error("无法保存输出图像: " + out_path);
//    }
//}
//
//
//Vec3b ImageRegister::inter_linear(double col, double row, const Mat& img) const {
//    // 边界检查：当坐标超出源图像范围时返回黑色
//    if (col < 0 || col >= img.cols || row < 0 || row >= img.rows) {
//        return Vec3b(0, 0, 0);
//    }
//
//    int x0 = static_cast<int>(col);
//    int y0 = static_cast<int>(row);
//
//    // 确保不越界
//    int x1 = min(x0 + 1, img.cols - 1);
//    int y1 = min(y0 + 1, img.rows - 1);
//
//    // 防止除零错误：当x0等于img.cols-1或y0等于img.rows-1时
//    double dx = 0.0;
//    double dy = 0.0;
//    if (x0 < img.cols - 1) dx = col - x0;
//    if (y0 < img.rows - 1) dy = row - y0;
//
//    // 计算权重
//    double w00 = (1.0 - dx) * (1.0 - dy);
//    double w10 = dx * (1.0 - dy);
//    double w01 = (1.0 - dx) * dy;
//    double w11 = dx * dy;
//
//    // 获取四个角点的像素值
//    Vec3b p00 = img.at<Vec3b>(y0, x0);
//    Vec3b p10 = img.at<Vec3b>(y0, x1);
//    Vec3b p01 = img.at<Vec3b>(y1, x0);
//    Vec3b p11 = img.at<Vec3b>(y1, x1);
//
//    // 双线性插值计算
//    Vec3b result;
//    for (int i = 0; i < 3; i++) {
//        double value = w00 * p00[i] + w10 * p10[i] + w01 * p01[i] + w11 * p11[i];
//
//        // 确保值在0-255范围内
//        result[i] = static_cast<uchar>(std::clamp(value, 0.0, 255.0));
//    }
//    return result;
//}
//
//Mat ImageRegister::warpImage(const Mat& src_img, const string& output_path) const {
//    // 1. 计算原始影像经变换后的边界范围
//    auto [minX, maxX, minY, maxY] = calculateTransformedBounds(src_img);
//
//    // 2. 创建目标图像（基于变换后的边界）
//    int width = cvCeil(maxX - minX);
//    int height = cvCeil(maxY - minY);
//    Mat dst_img(height, width, src_img.type());
//
//    // 3. 遍历原始图像的每个像素
//    for (int y = 0; y < src_img.rows; y++) {
//        for (int x = 0; x < src_img.cols; x++) {
//            // 计算变换后坐标
//            auto [tX, tY] = transform(x, y);
//
//            // 转换到目标图像坐标
//            int dstX = cvRound(tX - minX);
//            int dstY = cvRound(tY - minY);
//
//            // 确保在目标图像范围内
//            if (dstX >= 0 && dstX < width && dstY >= 0 && dstY < height) {
//                dst_img.at<Vec3b>(dstY, dstX) = src_img.at<Vec3b>(y, x);
//            }
//        }
//    }
//
//    // 4. 保存图像
//    if (!output_path.empty()) {
//        bool success = imwrite(output_path, dst_img);
//        if (success) {
//            cout << "配准结果已保存到: " << output_path << endl;
//        }
//        else {
//            cerr << "错误：无法保存图像到 " << output_path << endl;
//            throw runtime_error("无法保存图像");
//        }
//    }
//
//    return dst_img;
//}
//
//
//     逆变换：将目标坐标(X,Y)映射回原始影像坐标(x,y)
//
//Vec3b inter_linear(double col, double row, const Mat& img) const;
//Mat warpImage(const Mat& src_img, const string& output_path) const;
//tuple<double, double, double, double> calculateTransformedBounds(const Mat& img) const;
//
//
//
// 辅助函数：计算变换后的边界
//tuple<double, double, double, double> ImageRegister::calculateTransformedBounds(const Mat& img) const {
//    double minX = numeric_limits<double>::max();
//    double maxX = numeric_limits<double>::min();
//    double minY = numeric_limits<double>::max();
//    double maxY = numeric_limits<double>::min();
//
//    double minX_ori = numeric_limits<double>::max();
//    double maxX_ori = numeric_limits<double>::min();
//    double minY_ori = numeric_limits<double>::max();
//    double maxY_ori = numeric_limits<double>::min();
//
//    // 检查图像四个角点
//    vector<Point> corners = { {0,0}, {img.cols,0}, {0,img.rows}, {img.cols, img.rows} };//像素坐标
//
//    for (auto& corner : corners) {
//        double x = corner.x;
//        double y = corner.y;
//        minX_ori = min(minX_ori, x);
//        maxX_ori = max(maxX_ori, x);
//        minY_ori = min(minY_ori, y);
//        maxY_ori = max(maxY_ori, y);
//
//        auto [tX, tY] = polynomialSecondTransform(corner.x, corner.y);
//
//        minX = min(minX, tX);
//        maxX = max(maxX, tX);
//        minY = min(minY, tY);
//        maxY = max(maxY, tY);
//    }
//
//    cout << "变换前边界：" << endl;
//    cout << "X: " << minX_ori << " - " << maxX_ori << ", Y : " << minY_ori << " - " << maxY_ori << endl;
//    cout << "变换后边界：" << endl;
//    cout << "X: " << minX << " - " << maxX << ", Y : " << minY << " - " << maxY << endl;
//
//    return make_tuple(minX, maxX, minY, maxY);
//}
//
//
//
///*---------------------------------旧二阶多项式---------------------------------*/
////一次求解系数
//void ImageRegistration::polynomialSecond() {
//    const int n = points.size();
//    double A[6][6] = { 0 };
//    double Bx[6] = { 0 }, By[6] = { 0 };
//
//    for (const auto& pt : points) {
//        double terms[6];
//        computeTerms(pt.x, pt.y, terms);
//
//        for (int i = 0; i < 6; ++i) {
//            Bx[i] += terms[i] * pt.X;//AT*X
//            By[i] += terms[i] * pt.Y;
//            for (int j = 0; j < 6; ++j) {
//                A[i][j] += terms[i] * terms[j];//AT*A
//            }
//        }
//    }
//
//    auto solve = [](const double A[6][6], const double B[6], vector<double>& coeff) {
//        double A_copy[6][6];
//        double B_copy[6];
//        memcpy(A_copy, A, sizeof(A_copy));
//        memcpy(B_copy, B, sizeof(B_copy));
//
//        // 高斯消元求解
//        for (int i = 0; i < 6; ++i) {
//            // 寻找主元
//            int maxRow = i;
//            for (int k = i + 1; k < 6; k++) {
//                if (fabs(A_copy[k][i]) > fabs(A_copy[maxRow][i])) {
//                    maxRow = k;
//                }
//            }
//
//            // 交换行
//            if (maxRow != i) {
//                for (int j = i; j < 6; j++) {
//                    swap(A_copy[i][j], A_copy[maxRow][j]);
//                }
//                swap(B_copy[i], B_copy[maxRow]);
//            }
//
//            // 归一化
//            double pivot = A_copy[i][i];
//            for (int j = i; j < 6; j++) {
//                A_copy[i][j] /= pivot;
//            }
//            B_copy[i] /= pivot;
//
//            // 消元
//            for (int k = 0; k < 6; k++) {
//                if (k == i) continue;
//                double factor = A_copy[k][i];
//                for (int j = i; j < 6; j++) {
//                    A_copy[k][j] -= factor * A_copy[i][j];
//                }
//                B_copy[k] -= factor * B_copy[i];
//            }
//        }
//
//        coeff.assign(B_copy, B_copy + 6);
//        };
//
//    solve(A, Bx, a);
//    solve(A, By, b);
//}
//
////迭代求解系数
//void ImageRegistration::polynomialSecondIter() {
//    int n = points.size();
//    for (int iter = 0; iter < max_iter; ++iter) {
//        double ATA[6][6] = { 0 };
//        double ATb_X[6] = { 0 }, ATb_Y[6] = { 0 };
//
//        for (int k = 0; k < n; ++k) {
//            double x = points[k].x, y = points[k].y;
//            double xi[6] = { 1, x, y, x * x, x * y, y * y };
//
//            //预测当前点的坐标
//            double Xc = 0, Yc = 0;
//            for (int i = 0; i < 6; ++i) {
//                Xc += a[i] * xi[i];
//                Yc += b[i] * xi[i];
//            }
//
//            double LX = points[k].X - Xc;
//            double LY = points[k].Y - Yc;
//
//            for (int i = 0; i < 6; ++i) {
//                for (int j = 0; j < 6; ++j)
//                    ATA[i][j] += xi[i] * xi[j];
//                ATb_X[i] += xi[i] * LX;
//                ATb_Y[i] += xi[i] * LY;
//            }
//        }
//
//        auto solve = [](double A[6][6], double b[6], vector<double>& delta) {
//            int n = 6;
//            double A_copy[6][6], b_copy[6];
//            memcpy(A_copy, A, sizeof(A_copy));
//            memcpy(b_copy, b, sizeof(b_copy));
//
//            for (int i = 0; i < n; ++i) {
//                double pivot = A_copy[i][i];
//                for (int j = 0; j < n; ++j) A_copy[i][j] /= pivot;
//                b_copy[i] /= pivot;
//
//                for (int k = 0; k < n; ++k) {
//                    if (k == i) continue;
//                    double factor = A_copy[k][i];
//                    for (int j = 0; j < n; ++j)
//                        A_copy[k][j] -= factor * A_copy[i][j];
//                    b_copy[k] -= factor * b_copy[i];
//                }
//            }
//            delta.resize(n);
//            for (int i = 0; i < n; ++i)
//                delta[i] = b_copy[i];
//            };
//
//        vector<double> da, db;
//        solve(ATA, ATb_X, da);
//        solve(ATA, ATb_Y, db);
//
//        double max_diff = 0;
//        for (int i = 0; i < 6; ++i) {
//            a[i] += da[i];
//            b[i] += db[i];
//            max_diff = max({ max_diff, fabs(da[i]), fabs(db[i]) });
//        }
//
//        cout << "迭代 " << iter + 1 << " 次，最大参数增量：" << max_diff << endl;
//        if (max_diff < epsilon) break;
//    }
//
//}
//
//    6. 可选：残差分析
//    double residualX = 0.0, residualY = 0.0;
//    for (const auto& pt : points) {
//        double terms[6];
//        computeTerms(pt.x, pt.y, terms);
//        double predX = 0, predY = 0;
//        for (int i = 0; i < 6; i++) {
//            predX += a[i] * terms[i];
//            predY += b[i] * terms[i];
//        }
//        double dx = predX - pt.X;
//        double dy = predY - pt.Y;
//        cout << fixed<<setprecision(7);
//        cout <<"dx= " << dx << "   dy=" << dy << endl;
//        residualX += (predX - pt.X) * (predX - pt.X);
//        residualY += (predY - pt.Y) * (predY - pt.Y);
//    }
//    residualX = std::sqrt(residualX / n);
//    residualY = std::sqrt(residualY / n);
//    std::cout << "X方向RMS误差: " << residualX << ", Y方向RMS误差: " << residualY << std::endl;
//
//
// 计算逆变换参数
//void ImageRegistration::computeInverseAffine() {
//    // 初始化正规方程矩阵
//    double AtA[3][3] = { {0} };
//    double Atb_x[3] = { 0 };
//    double Atb_y[3] = { 0 };
//
//    // 使用地理坐标作为输入，像素坐标作为输出
//    for (const auto& pt : points) {
//        const double w = 1.0;
//        const double x = pt.X;  // 地理坐标X
//        const double y = pt.Y;  // 地理坐标Y
//
//        // 更新AtA矩阵
//        AtA[0][0] += w * w;
//        AtA[0][1] += w * x;
//        AtA[0][2] += w * y;
//
//        AtA[1][0] += x * w;
//        AtA[1][1] += x * x;
//        AtA[1][2] += x * y;
//
//        AtA[2][0] += y * w;
//        AtA[2][1] += y * x;
//        AtA[2][2] += y * y;
//
//        // 更新Atb向量（目标是像素坐标）
//        Atb_x[0] += w * pt.x;
//        Atb_x[1] += x * pt.x;
//        Atb_x[2] += y * pt.x;
//
//        Atb_y[0] += w * pt.y;
//        Atb_y[1] += x * pt.y;
//        Atb_y[2] += y * pt.y;
//    }
//
//    // 解算方程组
//    solveLinearSystem(AtA, Atb_x, a_inv[0], a_inv[1], a_inv[2]);
//    solveLinearSystem(AtA, Atb_y, b_inv[0], b_inv[1], b_inv[2]);
//}
//
//void ImageRegistration::applyInverseAffineTransform(double geo_x, double geo_y,
//    double& pixel_x, double& pixel_y) {
//    pixel_x = a_inv[0] + a_inv[1] * geo_x + a_inv[2] * geo_y;
//    pixel_y = b_inv[0] + b_inv[1] * geo_x + b_inv[2] * geo_y;
//}
//
//
//    void computeInverseAffine();
//    void applyInverseAffineTransform(double geo_x, double geo_y, double& pixel_x, double& pixel_y);
//
//vector<GCP> test = {
//    {873.010261,1853.634821,9193.175453,2257.086108},
//    {4372.042622,822.174501,14141.819569,2013.723607},
//    {3269.221049,6384.988684,11023.054513,7271.787693},
//    {2079.150479,9269.023362,8591.055172,9861.029994},
//    {1162.590485,14016.247327,5971.600114,14356.008040},
//    //{1899.197153,16706.070374,6153.063547,17183.166111},
//    {1930.218271,19992.608488,5220.330307,20440.308025},
//    //{899.270187,22189.576614,3214.007983,22385.724314},
//    //{462.663365,23805.056296,2160.940958,23886.144669},
//    //{1665.941833,21506.218402,4424.816780,21877.832477},
//    {3479.329542,23579.071065,6204.758520,24331.876938},
//    {6736.816349,22819.132840,10724.889337,24305.177195},
//    //{7945.346171,20160.427417,13108.012149,21944.498436},
//    {9798.559935,17773.375382,16262.655350,19995.944913},
//    {10341.878510,16268.323124,17428.765502,18629.029271},
//    //{16775.459391,20641.310413,24598.696494,24401.206382},
//    {23367.413516,15480.972187,34845.024681,20792.653030},
//    {24264.442266,18581.694308,35086.391172,24063.985376},
//    {22522.438317,15861.979134,33616.183066,20978.091020},
//    //{24424.606490,13393.944179,36875.379341,18966.879026},
//    //{21506.742560,12986.178514,33144.399177,17901.207714},
//    //{22957.436341,6838.146902,36930.909167,12151.723409},
//    {23221.731665,2367.615367,38642.528087,7794.663185},
//    {23372.400817,510.199438,39408.304241,5992.264730},
//    //{20206.299352,2366.422236,34647.022505,7106.059310},
//    {18342.623946,421.503628,32775.746199,4758.765237},
//    //{16707.332561,1503.873218,30284.289965,5460.150617},
//    //{17796.369339,5559.891228,30495.354279,9716.673998}
//    };
//
//
//
//vector<GCP> corPoints = {
//    {4411,4605,121.696195,41.761083},
//    {3,213,121.463808,42.032893},
//    {8819,213,122.062794,41.931390},
//    {8819,8998,121.926471,41.488610},
//    {0,8998,121.331258,41.589765}
//};
//
//
//vector<GCP> gcps = {
//{16322.75, 2068.00, 2139.25, 255.00},
////{8778.75, 5731.50, 467.25, 1977.75},
//{ 9408.00,10580.00,1008.50,3637.50 },
//{ 5546.00,23993.75,1048.75,8556.75 },
//{ 12337.75,19510.00,2470.57,6589.29 },
////{ 36332.50,5686.50,7610.00,327.00 },
//{ 30422.25,11405.75,6538.43,2683.29 },
////{ 36991.00,16355.75,8642.00,4019.00 },
//{ 25521.25,25227.00,6361.00,7805.00 },
//{ 32961.00,23936.00,8198.29,6907.71 }
//};
//
////
//
//vector<GCP> checkPoints = {
//{18493.781228,7422.255823,30853.490233,11714.762545},
//{15142.806594,8530.322920,26087.113353,12054.006013},
//{10695.510419,10276.752343,19687.043235,12781.722284},
//{11766.133405,6530.331209,22226.721460,9316.043692}
//};
//
//
//    Mat src_img = imread("E:/testImage/pan.tif");
//    Mat ref_img = imread("E:/testImage/ref.tif");
//    if (src_img.empty() || ref_img.empty()) {
//        cerr << "无法加载源图像" << endl;
//        return 1;
//    }
//
//单应性矩阵
//    /*vector<double> matMul(const std::vector<double>& A, const std::vector<double>& B, int m, int p, int n);
//    vector<double> matTranspose(const std::vector<double>& A, int m, int n);
//    vector<double> solveLinearSystem(std::vector<double> A, std::vector<double> b, int n);
//    vector<double> solveHomography(const std::vector<GCP>& points);
//    pair<double, double> applyHomography(const GCP& point, const std::vector<double>& H);*/
//     矩阵乘法 A(m×p) * B(p×n) -> C(m×n)
//    vector<double> ImageRegistration::matMul(const std::vector<double>& A, const std::vector<double>& B, int m, int p, int n) {
//        std::vector<double> C(m * n, 0.0);
//        for (int i = 0; i < m; i++) {
//            for (int k = 0; k < p; k++) {
//                double a_ik = A[i * p + k];
//                for (int j = 0; j < n; j++) {
//                    C[i * n + j] += a_ik * B[k * n + j];
//                }
//            }
//        }
//        return C;
//    }
//    
//    // 矩阵转置 A(m×n) -> AT(n×m)
//    vector<double> ImageRegistration::matTranspose(const std::vector<double>& A, int m, int n) {
//        std::vector<double> AT(n * m);
//        for (int i = 0; i < m; i++) {
//            for (int j = 0; j < n; j++) {
//                AT[j * m + i] = A[i * n + j];
//            }
//        }
//        return AT;
//    }
//    
//    // 求解线性方程组 Ax = b (A为n×n矩阵，b为n维向量)
//    vector<double> ImageRegistration::solveLinearSystem(std::vector<double> A, std::vector<double> b, int n) {
//        // 增广矩阵 [A | b]
//        std::vector<double> Ab(n * (n + 1));
//        for (int i = 0; i < n; i++) {
//            for (int j = 0; j < n; j++) {
//                Ab[i * (n + 1) + j] = A[i * n + j];
//            }
//            Ab[i * (n + 1) + n] = b[i];
//        }
//    
//        // 高斯消元法
//        for (int i = 0; i < n; i++) {
//            // 寻找主元
//            int pivot = i;
//            for (int j = i + 1; j < n; j++) {
//                if (std::abs(Ab[j * (n + 1) + i]) > std::abs(Ab[pivot * (n + 1) + i])) {
//                    pivot = j;
//                }
//            }
//    
//            // 交换行
//            for (int k = 0; k <= n; k++) {
//                std::swap(Ab[i * (n + 1) + k], Ab[pivot * (n + 1) + k]);
//            }
//    
//            // 奇异矩阵检测
//            if (std::abs(Ab[i * (n + 1) + i]) < 1e-10) {
//                return {}; // 返回空向量表示求解失败
//            }
//    
//            // 归一化
//            double diag = Ab[i * (n + 1) + i];
//            for (int k = i; k <= n; k++) {
//                Ab[i * (n + 1) + k] /= diag;
//            }
//    
//            // 消元
//            for (int j = 0; j < n; j++) {
//                if (j != i) {
//                    double factor = Ab[j * (n + 1) + i];
//                    for (int k = i; k <= n; k++) {
//                        Ab[j * (n + 1) + k] -= factor * Ab[i * (n + 1) + k];
//                    }
//                }
//            }
//        }
//    
//        // 提取解向量
//        std::vector<double> x(n);
//        for (int i = 0; i < n; i++) {
//            x[i] = Ab[i * (n + 1) + n];
//        }
//        return x;
//    }
//    
//    vector<double> ImageRegistration::solveHomography(const std::vector<GCP>& points) {
//        const int numPoints = points.size();
//        if (numPoints < 4) {
//            return {}; // 至少需要4个点
//        }
//    
//        // 构建系数矩阵A (2n×8)和观察向量B (2n)
//        std::vector<double> A(2 * numPoints * 8, 0.0);
//        std::vector<double> B(2 * numPoints);
//    
//        for (int i = 0; i < numPoints; i++) {
//            double x = points[i].x;
//            double y = points[i].y;
//            double X = points[i].X;
//            double Y = points[i].Y;
//    
//            // 第一个方程: 对应X坐标
//            int row = 2 * i;
//            A[row * 8 + 0] = x;
//            A[row * 8 + 1] = y;
//            A[row * 8 + 2] = 1;
//            A[row * 8 + 3] = 0;
//            A[row * 8 + 4] = 0;
//            A[row * 8 + 5] = 0;
//            A[row * 8 + 6] = -x * X;
//            A[row * 8 + 7] = -y * X;
//            B[row] = X;
//    
//            // 第二个方程: 对应Y坐标
//            row = 2 * i + 1;
//            A[row * 8 + 0] = 0;
//            A[row * 8 + 1] = 0;
//            A[row * 8 + 2] = 0;
//            A[row * 8 + 3] = x;
//            A[row * 8 + 4] = y;
//            A[row * 8 + 5] = 1;
//            A[row * 8 + 6] = -x * Y;
//            A[row * 8 + 7] = -y * Y;
//            B[row] = Y;
//        }
//    
//        // 构建正规方程: A^T * A * x = A^T * b
//        std::vector<double> AT = matTranspose(A, 2 * numPoints, 8);
//        std::vector<double> ATA = matMul(AT, A, 8, 2 * numPoints, 8); // 8×8 矩阵
//        std::vector<double> ATB = matMul(AT, B, 8, 2 * numPoints, 1); // 8×1 向量
//    
//        // 求解正规方程
//        std::vector<double> solution = solveLinearSystem(ATA, ATB, 8);
//    
//        if (solution.empty()) {
//            return {}; // 解算失败
//        }
//    
//        // 构建单应性矩阵 (3×3)
//        std::vector<double> H(9);
//        for (int i = 0; i < 8; i++) {
//            H[i] = solution[i];
//        }
//        H[8] = 1.0; // h33 = 1
//    
//        return H;
//    }
//    
//    
//    // 应用单应性矩阵预测坐标
//    pair<double, double> ImageRegistration::applyHomography(const GCP& point, const std::vector<double>& H) {
//        // 检查单应性矩阵有效性
//        if (H.size() != 9) {
//            return { 0.0, 0.0 }; // 无效矩阵返回(0,0)
//        }
//    
//        // 原始坐标
//        double x = point.x;
//        double y = point.y;
//    
//        // 计算分子和分母
//        double X_prime = H[0] * x + H[1] * y + H[2];
//        double Y_prime = H[3] * x + H[4] * y + H[5];
//        double W_prime = H[6] * x + H[7] * y + H[8];
//    
//        // 处理奇异情况（分母接近0）
//        if (std::abs(W_prime) < 1e-10) {
//            return { 0.0, 0.0 }; // 防止除以零
//        }
//    
//        // 透视除法得到最终坐标
//        double X_pred = X_prime / W_prime;
//        double Y_pred = Y_prime / W_prime;
//    
//        return { X_pred, Y_pred };
//    }
//
//
//
//
//void ImageRegistration::computeTransformedImageRange(double imageWidth, double imageHeight) {
//    // 确保多项式系数已计算
//    if (a.empty() || b.empty()) {
//        polynomialSecond(); // 计算变换系数
//    }
//
//    // 图像四个角点（顺时针：左上、右上、右下、左下）
//    double corners[4][2] = {
//        {0.0, 0.0},                   // 左上
//        {imageWidth, 0.0},            // 右上
//        {imageWidth, imageHeight},    // 右下
//        {0.0, imageHeight}            // 左下
//    };
//
//    // 初始化范围值
//    minX = std::numeric_limits<double>::max();
//    maxX = std::numeric_limits<double>::min();
//    minY = std::numeric_limits<double>::max();
//    maxY = std::numeric_limits<double>::min();
//
//    // 对每个角点进行变换并更新范围
//    for (int i = 0; i < 4; ++i) {
//        std::pair<double, double> transformed =
//            polynomialSecondTransform(corners[i][0], corners[i][1]);
//
//        double x_trans = transformed.first;
//        double y_trans = transformed.second;
//
//        // 更新X范围
//        if (x_trans < minX) minX = x_trans;
//        if (x_trans > maxX) maxX = x_trans;
//
//        // 更新Y范围
//        if (y_trans < minY) minY = y_trans;
//        if (y_trans > maxY) maxY = y_trans;
//    }
//}
//
//void ImageRegistration::warpAndSaveImage(const std::string& outputPath, const cv::Mat& originalImage) {
//    // 1. 计算变换后的图像范围
//    computeTransformedImageRange(originalImage.cols, originalImage.rows);
//
//    // 2. 计算配准后图像的宽度和高度
//    int warpedWidth = static_cast<int>(std::ceil(maxX) - std::floor(minX));
//    int warpedHeight = static_cast<int>(std::ceil(maxY) - std::floor(minY));
//
//    // 3. 创建配准后的图像（使用相同类型和3通道）
//    cv::Mat warpedImage(warpedHeight, warpedWidth, originalImage.type());
//
//    // 4. 计算配准后的起始坐标
//    double startX = std::floor(minX);
//    double startY = std::floor(minY);
//
//    // 5. 遍历配准后图像的每个像素
//    for (int i = 0; i < warpedHeight; ++i) {
//        for (int j = 0; j < warpedWidth; ++j) {
//            // 计算当前像素在配准后图像中的坐标
//            double worldX = startX + j;
//            double worldY = startY + i;
//
//            // 使用逆变换找到在原始图像中的位置
//            auto origPos = polynomialSecondInverseTransform(worldX, worldY,1e-6,20);
//            double origX = origPos.first;
//            double origY = origPos.second;
//        //if (origX<minX || origX>maxX || origY<minY || origY>maxY)cout << "o";
//        //    if (origX<minX || origX>maxX && origX<minX || origX>maxX)cout << "i";
//
//            // 使用双线性插值获取原始图像中的像素值
//            cv::Vec3b pixel = inter_linear(origY, origX, originalImage);
//
//            // 填充像素到配准后的图像
//            warpedImage.at<cv::Vec3b>(i, j) = pixel;
//        }
//    }
//
//    // 6. 保存配准后的图像
//    cv::imwrite(outputPath, warpedImage);
//}
//
//Vec3b ImageRegistration::inter_linear(double y, double x, const cv::Mat& img) const {
//    const int width = img.cols;
//    const int height = img.rows;
//
//    // 边界安全处理（clamp到[0, width-1]和[0, height-1]）
//    x = std::clamp(x, 0.0, width - 1.0);
//    y = std::clamp(y, 0.0, height - 1.0);
//
//    int x0 = static_cast<int>(x);
//    int y0 = static_cast<int>(y);
//    int x1 = std::min(x0 + 1, width - 1);
//    int y1 = std::min(y0 + 1, height - 1);
//
//    double dx = x - x0;
//    double dy = y - y0;
//
//    // 双线性插值计算
//    cv::Vec3b p00 = img.at<cv::Vec3b>(y0, x0);
//    cv::Vec3b p01 = img.at<cv::Vec3b>(y0, x1);
//    cv::Vec3b p10 = img.at<cv::Vec3b>(y1, x0);
//    cv::Vec3b p11 = img.at<cv::Vec3b>(y1, x1);
//
//    cv::Vec3b result;
//    for (int c = 0; c < 3; ++c) {
//        double value = (1 - dx) * (1 - dy) * p00[c] +
//            dx * (1 - dy) * p01[c] +
//            (1 - dx) * dy * p10[c] +
//            dx * dy * p11[c];
//        result[c] = cv::saturate_cast<uchar>(value);
//    }
//    return result;
//}
//
//
//void ImageRegistration::warpAndSaveImage(const std::string& outputPath,
//        const cv::Mat& originalImage,
//        int customWidth,
//        int customHeight) {
//        computeTransformedImageRange(originalImage.cols, originalImage.rows);
//    
//        // 设置输出尺寸（支持自定义）
//        int warpedWidth, warpedHeight;
//        if (customWidth > 0 && customHeight > 0) {
//            warpedWidth = customWidth;
//            warpedHeight = customHeight;
//        }
//        else {
//            warpedWidth = static_cast<int>(std::ceil(maxX - minX));
//            warpedHeight = static_cast<int>(std::ceil(maxY - minY));
//        }
//    
//        cv::Mat warpedImage(warpedHeight, warpedWidth, originalImage.type());
//    
//        // 计算坐标映射关系
//        double scaleX = (maxX - minX) / warpedWidth;
//        double scaleY = (maxY - minY) / warpedHeight;
//    
//        for (int i = 0; i < warpedHeight; ++i) {
//            for (int j = 0; j < warpedWidth; ++j) {
//                // 使用中心点采样避免边缘偏移
//                double worldX = minX + (j + 0.5) * scaleX;
//                double worldY = minY + (i + 0.5) * scaleY;
//    
//                auto [origX, origY] = polynomialSecondInverseTransform(worldX, worldY, 1e-6, 20);
//                //if (origX < 0 || origX >= originalImage.cols ||
//                //    origY < 0 || origY >= originalImage.rows) {
//                //    warpedImage.at<cv::Vec3b>(i, j) = cv::Vec3b(0, 0, 255); // 标红错误像素
//                //    continue;
//                //}
//                // 边界安全处理移至inter_linear内部
//                cv::Vec3b pixel = inter_linear(origY, origX, originalImage);
//                warpedImage.at<cv::Vec3b>(i, j) = pixel;
//            }
//        }
//    
//        cv::imwrite(outputPath, warpedImage);
//    }
//
//pair<double, double> ImageRegistration::polynomialSecondInverseTransform(double X, double Y,double tol,int max_iter) const {
//    // 使用线性变换获得初始估计值（更高效收敛）
//    double det = a[1] * b[2] - a[2] * b[1];
//    double x = (b[2] * (X - a[0]) - a[2] * (Y - b[0])) / det;
//    double y = (-b[1] * (X - a[0]) + a[1] * (Y - b[0])) / det;
//
//    // 迭代求解非线性方程
//    for (int iter = 0; iter < max_iter; iter++) {
//        // 计算当前点(x,y)的函数值
//        auto [FX, FY] = polynomialSecondTransform(x, y);
//
//        // 计算函数值偏差
//        double f1 = FX - X;
//        double f2 = FY - Y;
//
//        // 检查收敛条件
//        if (std::abs(f1) < tol && std::abs(f2) < tol) {
//            break;
//        }
//
//        // 计算雅可比矩阵 (变换的导数矩阵)
//        double J11 = a[1] + 2 * a[3] * x + a[4] * y; // dFX/dx
//        double J12 = a[2] + a[4] * x + 2 * a[5] * y; // dFX/dy
//        double J21 = b[1] + 2 * b[3] * x + b[4] * y; // dFY/dx
//        double J22 = b[2] + b[4] * x + 2 * b[5] * y; // dFY/dy
//
//        // 计算雅可比行列式
//        double detJ = J11 * J22 - J12 * J21;
//
//        // 避免奇异矩阵
//        if (std::abs(detJ) < 1e-15) {
//            detJ = (detJ >= 0) ? 1e-15 : -1e-15;
//        }
//
//        // 牛顿迭代法计算新解
//        double x_new = x - (J22 * f1 - J12 * f2) / detJ;
//        double y_new = y - (-J21 * f1 + J11 * f2) / detJ;
//
//        // 更新解
//        x = x_new;
//        y = y_new;
//    }
//
//    return { x, y };
//}
//
//
//
///*************try************/
//pair<double, double> ImageRegistration::polynomialSecondInverseTransform(double X, double Y, double tol, int max_iter) const {
//    // 保持原有逻辑...
//    // 使用线性变换获得初始估计值（更高效收敛）
//    double det = a[1] * b[2] - a[2] * b[1];
//    double x = (b[2] * (X - a[0]) - a[2] * (Y - b[0])) / det;
//    double y = (-b[1] * (X - a[0]) + a[1] * (Y - b[0])) / det;
//    // 迭代求解非线性方程
//    for (int iter = 0; iter < max_iter; iter++) {
//        // 计算当前点(x,y)的函数值
//        auto [FX, FY] = polynomialSecondTransform(x, y);
//
//        // 计算函数值偏差
//        double f1 = FX - X;
//        double f2 = FY - Y;
//
//        // 检查收敛条件
//        if (std::abs(f1) < tol && std::abs(f2) < tol) {
//            break;
//        }
//
//        // 计算雅可比矩阵 (变换的导数矩阵)
//        double J11 = a[1] + 2 * a[3] * x + a[4] * y; // dFX/dx
//        double J12 = a[2] + a[4] * x + 2 * a[5] * y; // dFX/dy
//        double J21 = b[1] + 2 * b[3] * x + b[4] * y; // dFY/dx
//        double J22 = b[2] + b[4] * x + 2 * b[5] * y; // dFY/dy
//
//        // 计算雅可比行列式
//        double detJ = J11 * J22 - J12 * J21;
//
//        // 避免奇异矩阵
//        if (std::abs(detJ) < 1e-15) {
//            detJ = (detJ >= 0) ? 1e-15 : -1e-15;
//        }
//
//        // 牛顿迭代法计算新解
//        double x_new = x - (J22 * f1 - J12 * f2) / detJ;
//        double y_new = y - (-J21 * f1 + J11 * f2) / detJ;
//
//        // 更新解
//        x = x_new;
//        y = y_new;
//    }
//
//    // 添加坐标有效性检查
//    auto [FX, FY] = polynomialSecondTransform(x, y);
//    double errorX = FX - X;
//    double errorY = FY - Y;
//
//    // 统计逆变换误差
//    static int totalCalls = 0;
//    static int largeErrorCalls = 0;
//    totalCalls++;
//    if (std::abs(errorX) > 10 || std::abs(errorY) > 10) {
//        largeErrorCalls++;
//        if (largeErrorCalls < 10) {
//            std::cout << "逆变换误差较大: errorX=" << errorX
//                << ", errorY=" << errorY << std::endl;
//        }
//    }
//
//    if (totalCalls % 1000 == 0) {
//        std::cout << "逆变换统计: 总调用=" << totalCalls
//            << ", 大误差=" << largeErrorCalls
//            << " (" << (largeErrorCalls * 100.0 / totalCalls) << "%)" << std::endl;
//    }
//
//    return { x, y };
//}
//Vec3b ImageRegistration::inter_linear(double y, double x, const cv::Mat& img) const {
//    const int width = img.cols;
//    const int height = img.rows;
//    static int debugCount = 0;
//
//    // 边界安全处理
//    x = std::clamp(x, 0.0, static_cast<double>(width - 1));
//    y = std::clamp(y, 0.0, static_cast<double>(height - 1));
//
//    int x0 = static_cast<int>(x);
//    int y0 = static_cast<int>(y);
//    int x1 = std::min(x0 + 1, width - 1);
//    int y1 = std::min(y0 + 1, height - 1);
//
//    double dx = x - x0;
//    double dy = y - y0;
//
//    cv::Vec3b result(0, 0, 0);
//
//    try {
//        // 每1000次调用输出一次调试信息（避免过多输出）
//        if (debugCount % 1000 == 0) {
//            std::cout << "插值调试: x=" << x << ", y=" << y
//                << ", x0=" << x0 << ", y0=" << y0
//                << ", dx=" << dx << ", dy=" << dy << std::endl;
//        }
//        debugCount++;
//
//        // 处理多通道情况（重点解决4通道遥感影像问题）
//        if (img.channels() == 4) {
//            std::cout << "警告: 检测到4通道图像，使用前3通道进行插值" << std::endl;
//            cv::Mat threeChannelImg;
//            cv::Mat channels[4];
//            cv::split(img, channels);
//            cv::merge(channels, 3, threeChannelImg); // 取前3通道
//            return inter_linear(y, x, threeChannelImg);
//        }
//
//        // 根据图像类型处理（新增CV_32FC1等类型支持）
//        switch (img.type()) {
//        case CV_8UC3: {
//            cv::Vec3b p00 = img.at<cv::Vec3b>(y0, x0);
//            cv::Vec3b p01 = img.at<cv::Vec3b>(y0, x1);
//            cv::Vec3b p10 = img.at<cv::Vec3b>(y1, x0);
//            cv::Vec3b p11 = img.at<cv::Vec3b>(y1, x1);
//
//            // 输出插值计算过程（每1000次）
//            if (debugCount % 1000 == 0) {
//                std::cout << "  8UC3像素值: p00=(" << (int)p00[0] << "," << (int)p00[1] << "," << (int)p00[2] << ")" << std::endl;
//                std::cout << "  p01=(" << (int)p01[0] << "," << (int)p01[1] << "," << (int)p01[2] << ")" << std::endl;
//                std::cout << "  p10=(" << (int)p10[0] << "," << (int)p10[1] << "," << (int)p10[2] << ")" << std::endl;
//                std::cout << "  p11=(" << (int)p11[0] << "," << (int)p11[1] << "," << (int)p11[2] << ")" << std::endl;
//            }
//
//            for (int c = 0; c < 3; ++c) {
//                double value = (1 - dx) * (1 - dy) * p00[c] +
//                    dx * (1 - dy) * p01[c] +
//                    (1 - dx) * dy * p10[c] +
//                    dx * dy * p11[c];
//                result[c] = cv::saturate_cast<uchar>(value);
//            }
//            break;
//        }
//
//        case CV_16UC3: {
//            cv::Vec3w p00 = img.at<cv::Vec3w>(y0, x0);
//            cv::Vec3w p01 = img.at<cv::Vec3w>(y0, x1);
//            cv::Vec3w p10 = img.at<cv::Vec3w>(y1, x0);
//            cv::Vec3w p11 = img.at<cv::Vec3w>(y1, x1);
//
//            if (debugCount % 1000 == 0) {
//                std::cout << "  16UC3像素值: p00=(" << p00[0] << "," << p00[1] << "," << p00[2] << ")" << std::endl;
//            }
//
//            for (int c = 0; c < 3; ++c) {
//                double value = (1 - dx) * (1 - dy) * p00[c] +
//                    dx * (1 - dy) * p01[c] +
//                    (1 - dx) * dy * p10[c] +
//                    dx * dy * p11[c];
//                result[c] = cv::saturate_cast<uchar>(value / 256); // 16位转8位
//            }
//            break;
//        }
//
//        case CV_16UC1: {
//            ushort p00 = img.at<ushort>(y0, x0);
//            ushort p01 = img.at<ushort>(y0, x1);
//            ushort p10 = img.at<ushort>(y1, x0);
//            ushort p11 = img.at<ushort>(y1, x1);
//
//            if (debugCount % 1000 == 0) {
//                std::cout << "  16UC1像素值: p00=" << p00 << ", p01=" << p01 << std::endl;
//            }
//
//            double value = (1 - dx) * (1 - dy) * p00 +
//                dx * (1 - dy) * p01 +
//                (1 - dx) * dy * p10 +
//                dx * dy * p11;
//            uchar gray = cv::saturate_cast<uchar>(value / 256);
//            result[0] = result[1] = result[2] = gray;
//            break;
//        }
//
//        default:
//            // 通用处理方案，尝试获取像素值
//            try {
//                if (img.channels() == 3) {
//                    for (int c = 0; c < 3; ++c) {
//                        double p00 = img.at<cv::Vec<double, 3>>(y0, x0)[c];
//                        double p01 = img.at<cv::Vec<double, 3>>(y0, x1)[c];
//                        double p10 = img.at<cv::Vec<double, 3>>(y1, x0)[c];
//                        double p11 = img.at<cv::Vec<double, 3>>(y1, x1)[c];
//
//                        double value = (1 - dx) * (1 - dy) * p00 +
//                            dx * (1 - dy) * p01 +
//                            (1 - dx) * dy * p10 +
//                            dx * dy * p11;
//
//                        // 智能判断缩放因子（适用于高动态范围图像）
//                        if (value > 255) value /= 256; // 假设是16位值
//                        result[c] = cv::saturate_cast<uchar>(value);
//                    }
//                }
//                else if (img.channels() == 1) {
//                    double p00 = img.at<double>(y0, x0);
//                    double p01 = img.at<double>(y0, x1);
//                    double p10 = img.at<double>(y1, x0);
//                    double p11 = img.at<double>(y1, x1);
//
//                    double value = (1 - dx) * (1 - dy) * p00 +
//                        dx * (1 - dy) * p01 +
//                        (1 - dx) * dy * p10 +
//                        dx * dy * p11;
//
//                    if (value > 255) value /= 256;
//                    uchar gray = cv::saturate_cast<uchar>(value);
//                    result[0] = result[1] = result[2] = gray;
//                }
//            }
//            catch (...) {
//                std::cerr << "警告: 无法识别的图像类型，使用默认黑色" << std::endl;
//            }
//        }
//
//        // 输出最终插值结果（每1000次）
//        if (debugCount % 1000 == 0 && (result[0] == 0 && result[1] == 0 && result[2] == 0)) {
//            std::cout << "  插值结果: 黑色像素 (" << result[0] << "," << result[1] << "," << result[2] << ")" << std::endl;
//        }
//        else if (debugCount % 1000 == 0) {
//            std::cout << "  插值结果: (" << (int)result[0] << "," << (int)result[1] << "," << (int)result[2] << ")" << std::endl;
//        }
//
//    }
//    catch (const cv::Exception& e) {
//        std::cerr << "插值异常: " << e.what()
//            << ", 坐标: (" << x << "," << y << ")" << std::endl;
//    }
//
//    return result;
//}
//
//Vec3b ImageRegistration::inter_linear(double y, double x, const cv::Mat& img) const {
//    const int width = img.cols;
//    const int height = img.rows;
//
//    // 边界安全处理
//    x = std::clamp(x, 0.0, width - 1.0);
//    y = std::clamp(y, 0.0, height - 1.0);
//
//    int x0 = static_cast<int>(x);
//    int y0 = static_cast<int>(y);
//    int x1 = std::min(x0 + 1, width - 1);
//    int y1 = std::min(y0 + 1, height - 1);
//
//    double dx = x - x0;
//    double dy = y - y0;
//
//    // 根据图像类型选择合适的插值方法
//    cv::Vec3b result;
//
//    // 处理8位3通道图像
//    if (img.type() == CV_8UC3) {
//        cv::Vec3b p00 = img.at<cv::Vec3b>(y0, x0);
//        cv::Vec3b p01 = img.at<cv::Vec3b>(y0, x1);
//        cv::Vec3b p10 = img.at<cv::Vec3b>(y1, x0);
//        cv::Vec3b p11 = img.at<cv::Vec3b>(y1, x1);
//
//        for (int c = 0; c < 3; ++c) {
//            double value = (1 - dx) * (1 - dy) * p00[c] +
//                dx * (1 - dy) * p01[c] +
//                (1 - dx) * dy * p10[c] +
//                dx * dy * p11[c];
//            result[c] = cv::saturate_cast<uchar>(value);
//        }
//    }
//    // 处理16位3通道图像
//    else if (img.type() == CV_16UC3) {
//        cv::Vec3w p00 = img.at<cv::Vec3w>(y0, x0);
//        cv::Vec3w p01 = img.at<cv::Vec3w>(y0, x1);
//        cv::Vec3w p10 = img.at<cv::Vec3w>(y1, x0);
//        cv::Vec3w p11 = img.at<cv::Vec3w>(y1, x1);
//
//        for (int c = 0; c < 3; ++c) {
//            double value = (1 - dx) * (1 - dy) * p00[c] +
//                dx * (1 - dy) * p01[c] +
//                (1 - dx) * dy * p10[c] +
//                dx * dy * p11[c];
//            // 缩放到8位范围
//            result[c] = cv::saturate_cast<uchar>(value / 256);
//        }
//    }
//    // 处理单通道图像（灰度图）
//    else if (img.type() == CV_8UC1) {
//        uchar p00 = img.at<uchar>(y0, x0);
//        uchar p01 = img.at<uchar>(y0, x1);
//        uchar p10 = img.at<uchar>(y1, x0);
//        uchar p11 = img.at<uchar>(y1, x1);
//
//        double value = (1 - dx) * (1 - dy) * p00 +
//            dx * (1 - dy) * p01 +
//            (1 - dx) * dy * p10 +
//            dx * dy * p11;
//
//        // 复制到三个通道
//        result[0] = result[1] = result[2] = cv::saturate_cast<uchar>(value);
//    }
//    else {
//        // 默认返回黑色
//        std::cerr << "警告: 不支持的图像类型，使用默认值" << std::endl;
//    }
//
//    return result;
//}
//
//void ImageRegistration::warpAndSaveImage(const std::string& outputPath,
//    const cv::Mat& originalImage,
//    int customWidth,
//    int customHeight) {
//    computeTransformedImageRange(originalImage.cols, originalImage.rows);
//
//    // 设置输出尺寸
//    int warpedWidth, warpedHeight;
//    if (customWidth > 0 && customHeight > 0) {
//        warpedWidth = customWidth;
//        warpedHeight = customHeight;
//    }
//    else {
//        warpedWidth = static_cast<int>(std::ceil(maxX - minX));
//        warpedHeight = static_cast<int>(std::ceil(maxY - minY));
//    }
//
//    // 创建与原图相同类型的输出图像
//    cv::Mat warpedImage(warpedHeight, warpedWidth, originalImage.type());
//
//    // 计算坐标映射关系
//    double scaleX = (maxX - minX) / warpedWidth;
//    double scaleY = (maxY - minY) / warpedHeight;
//
//    // 调试信息：统计像素值
//    int blackPixels = 0;
//    int totalPixels = warpedWidth * warpedHeight;
//
//    for (int i = 0; i < warpedHeight; ++i) {
//        for (int j = 0; j < warpedWidth; ++j) {
//            // 使用中心点采样避免边缘偏移
//            double worldX = minX + (j + 0.5) * scaleX;
//            double worldY = minY + (i + 0.5) * scaleY;
//
//            auto [origX, origY] = polynomialSecondInverseTransform(worldX, worldY, 1e-6, 20);
//                        if (origX < 0 || origX >= originalImage.cols ||
//                   origY < 0 || origY >= originalImage.rows) {
//                   warpedImage.at<cv::Vec3b>(i, j) = cv::Vec3b(0, 0, 255); // 标红错误像素
//                   continue;
//               }
//            // 边界安全处理移至inter_linear内部
//            cv::Vec3b pixel = inter_linear(origY, origX, originalImage);
//            warpedImage.at<cv::Vec3b>(i, j) = pixel;
//
//            // 统计黑色像素
//            if (pixel[0] == 0 && pixel[1] == 0 && pixel[2] == 0) {
//                blackPixels++;
//            }
//        }
//    }
//
//    // 输出统计信息
//    std::cout << "处理完成，总像素: " << totalPixels
//        << ", 黑色像素: " << blackPixels
//        << " (" << (blackPixels * 100.0 / totalPixels) << "%)" << std::endl;
//
//    // 保存图像
//    bool saved = cv::imwrite(outputPath, warpedImage);
//    if (!saved) {
//        std::cerr << "警告: 图像保存失败，尝试转换为8位" << std::endl;
//
//        // 尝试转换为8位图像
//        cv::Mat convertedImage;
//        if (warpedImage.depth() == CV_16U) {
//            warpedImage.convertTo(convertedImage, CV_8U, 1.0 / 256.0);
//            saved = cv::imwrite(outputPath, convertedImage);
//            if (saved) {
//                std::cout << "成功: 已将16位图像转换为8位并保存" << std::endl;
//            }
//        }
//    }
//
//    if (!saved) {
//        std::cerr << "错误: 图像保存失败，请检查输出路径和权限" << std::endl;
//    }
//}
//
// 改进的逆变换函数（增加迭代次数和收敛检查）
//std::pair<double, double> ImageRegistration::polynomialSecondInverseTransform(
//    double X, double Y, double tol, int max_iter) const
//{
//    // 初始估计
//    double x = 0, y = 0;
//
//    for (int iter = 0; iter < max_iter; iter++) {
//        // 计算当前坐标的正变换值
//        auto [FX, FY] = polynomialSecondTransform(x, y);
//
//        // 计算误差
//        double dx = FX - X;
//        double dy = FY - Y;
//        double error = std::sqrt(dx * dx + dy * dy);
//
//        // 收敛检查
//        if (error < tol) {
//            return { x, y };
//        }
//
//        // 计算雅可比矩阵
//        double J11 = a[1] + 2 * a[3] * x + a[4] * y;
//        double J12 = a[2] + a[4] * x + 2 * a[5] * y;
//        double J21 = b[1] + 2 * b[3] * x + b[4] * y;
//        double J22 = b[2] + b[4] * x + 2 * b[5] * y;
//
//        // 雅可比行列式
//        double det = J11 * J22 - J12 * J21;
//
//        // 避免除以零
//        if (std::abs(det) < 1e-15) {
//            det = (det < 0) ? -1e-15 : 1e-15;
//        }
//
//        // 牛顿迭代更新
//        double delta_x = (J22 * dx - J12 * dy) / det;
//        double delta_y = (-J21 * dx + J11 * dy) / det;
//
//        x -= delta_x;
//        y -= delta_y;
//    }
//
//    return { x, y };
//}
//
//// 改进的插值函数（模板化支持多种类型）
//template <typename T>
//T ImageRegistration::interpolate(double y, double x, const cv::Mat& img) const
//{
//    int width = img.cols;
//    int height = img.rows;
//
//    // 安全边界处理
//    x = std::clamp(x, 0.0, static_cast<double>(width - 1));
//    y = std::clamp(y, 0.0, static_cast<double>(height - 1));
//
//    int x0 = static_cast<int>(x);
//    int y0 = static_cast<int>(y);
//    int x1 = (x0 < width - 1) ? x0 + 1 : x0;
//    int y1 = (y0 < height - 1) ? y0 + 1 : y0;
//
//    double dx = x - x0;
//    double dy = y - y0;
//    double omdx = 1.0 - dx;
//    double omdy = 1.0 - dy;
//
//    // 获取四个相邻像素
//    T p00 = img.at<T>(y0, x0);
//    T p01 = img.at<T>(y0, x1);
//    T p10 = img.at<T>(y1, x0);
//    T p11 = img.at<T>(y1, x1);
//
//    // 双线性插值
//    T result;
//    if constexpr (std::is_same_v<T, cv::Vec3b> || std::is_same_v<T, cv::Vec3w>) {
//        for (int c = 0; c < 3; c++) {
//            result[c] = cv::saturate_cast<typename T::value_type>(
//                omdx * omdy * p00[c] +
//                dx * omdy * p01[c] +
//                omdx * dy * p10[c] +
//                dx * dy * p11[c]);
//        }
//    }
//    else if constexpr (std::is_same_v<T, ushort>) {
//        result = static_cast<ushort>(
//            omdx * omdy * p00 +
//            dx * omdy * p01 +
//            omdx * dy * p10 +
//            dx * dy * p11);
//    }
//    else {
//        // 默认处理
//        result = static_cast<T>(
//            omdx * omdy * p00 +
//            dx * omdy * p01 +
//            omdx * dy * p10 +
//            dx * dy * p11);
//    }
//
//    return result;
//}
//
//
//void ImageRegistration::warpAndSaveImageGDAL(
//    const std::string& outputPath,
//    const std::string& inputImagePath,
//    int customWidth,
//    int customHeight)
//{
//    // 初始化GDAL库
//    GDALAllRegister();
//
//    // 打开输入图像
//    GDALDataset* poSrcDS = (GDALDataset*)GDALOpen(inputImagePath.c_str(), GA_ReadOnly);
//    if (poSrcDS == NULL) {
//        std::cerr << "无法打开源图像: " << inputImagePath << std::endl;
//        return;
//    }
//
//    // 获取图像信息
//    const int srcWidth = poSrcDS->GetRasterXSize();
//    const int srcHeight = poSrcDS->GetRasterYSize();
//    const int bandCount = poSrcDS->GetRasterCount();
//    const GDALDataType dataType = poSrcDS->GetRasterBand(1)->GetRasterDataType();
//
//    // 计算变换后的图像范围（如果需要）
//    if (minX == maxX || minY == maxY) {
//        computeTransformedImageRange(srcWidth, srcHeight);
//    }
//
//    // 计算输出尺寸
//    int dstWidth = (customWidth > 0) ? customWidth : static_cast<int>(maxX - minX);
//    int dstHeight = (customHeight > 0) ? customHeight : static_cast<int>(maxY - minY);
//
//    // 创建输出数据集
//    GDALDriver* poDriver = GetGDALDriverManager()->GetDriverByName("GTiff");
//    if (poDriver == NULL) {
//        std::cerr << "无法获取GeoTIFF驱动程序" << std::endl;
//        GDALClose(poSrcDS);
//        return;
//    }
//
//    // 设置创建选项
//    char** papszOptions = NULL;
//    papszOptions = CSLSetNameValue(papszOptions, "COMPRESS", "LZW");
//    papszOptions = CSLSetNameValue(papszOptions, "TILED", "YES");
//    papszOptions = CSLSetNameValue(papszOptions, "BIGTIFF", "IF_SAFER");
//
//    GDALDataset* poDstDS = poDriver->Create(
//        outputPath.c_str(), dstWidth, dstHeight, bandCount, dataType, papszOptions);
//    CSLDestroy(papszOptions);
//
//    if (poDstDS == NULL) {
//        std::cerr << "无法创建目标图像: " << outputPath << std::endl;
//        GDALClose(poSrcDS);
//        return;
//    }
//
//    // 设置仿射变换参数
//    double adfGeoTransform[6];
//    adfGeoTransform[0] = minX; // 左上角x坐标
//    adfGeoTransform[1] = (maxX - minX) / dstWidth;  // 东西方向分辨率
//    adfGeoTransform[2] = 0.0;  // 旋转角度
//    adfGeoTransform[3] = maxY; // 左上角y坐标
//    adfGeoTransform[4] = 0.0;  // 旋转角度
//    adfGeoTransform[5] = -(maxY - minY) / dstHeight; // 南北方向分辨率（负值表示北高南低）
//    poDstDS->SetGeoTransform(adfGeoTransform);
//
//    // 创建空间参考系统（假定的经纬度坐标系）
//    OGRSpatialReference oSRS;
//    oSRS.SetWellKnownGeogCS("WGS84"); // 使用WGS84坐标系
//    char* pszSRS_WKT = NULL;
//    oSRS.exportToWkt(&pszSRS_WKT);
//    poDstDS->SetProjection(pszSRS_WKT);
//    CPLFree(pszSRS_WKT);
//
//    // 使用GDAL Warp API进行重采样
//    GDALWarpOptions* psWarpOptions = GDALCreateWarpOptions();
//
//    // 设置输入和输出数据集
//    psWarpOptions->hSrcDS = poSrcDS;
//    psWarpOptions->hDstDS = poDstDS;
//
//    // 设置重采样方法
//    psWarpOptions->eResampleAlg = GRA_Bilinear;
//
//    // 设置转换方法 - 多项式变换
//    psWarpOptions->pTransformerArg = GDALCreateGenImgProjTransformer2(
//        poSrcDS, poDstDS, NULL);
//    psWarpOptions->pfnTransformer = GDALGenImgProjTransform;
//
//    // 设置多项式系数
//    psWarpOptions->papszWarpOptions = CSLSetNameValue(
//        psWarpOptions->papszWarpOptions, "POLYNOMIAL_DEGREE", "2");
//
//    // 准备系数列表
//    std::string coefs = CPLSPrintf("%.18g,%.18g,%.18g,%.18g,%.18g,%.18g,%.18g,%.18g,%.18g,%.18g,%.18g,%.18g",
//        a[0], a[1], a[2], a[3], a[4], a[5],
//        b[0], b[1], b[2], b[3], b[4], b[5]);
//
//    psWarpOptions->papszWarpOptions = CSLSetNameValue(
//        psWarpOptions->papszWarpOptions, "POLYNOMIAL_COEFS", coefs.c_str());
//
//    // 执行重采样
//    GDALWarpOperation oOperation;
//    if (oOperation.Initialize(psWarpOptions) == CE_None) {
//        CPLErr eErr = oOperation.ChunkAndWarpImage(0, 0, dstWidth, dstHeight);
//        if (eErr != CE_None) {
//            std::cerr << "重采样失败: " << CPLGetLastErrorMsg() << std::endl;
//        }
//    }
//    else {
//        std::cerr << "初始化GDAL Warp操作失败" << std::endl;
//    }
//
//    // 清理资源
//    if (psWarpOptions->pTransformerArg) {
//        GDALDestroyGenImgProjTransformer(psWarpOptions->pTransformerArg);
//    }
//    GDALDestroyWarpOptions(psWarpOptions);
//    GDALClose(poDstDS);
//    GDALClose(poSrcDS);
//
//    std::cout << "GDAL重采样完成，结果保存到: " << outputPath << std::endl;
//}
//
//
//
//
//void ImageRegistration::saveGeoTIFF(
//    const std::string& outputPath,
//    const cv::Mat& image,
//    double minX,
//    double minY,
//    double pixelSizeX,
//    double pixelSizeY)
//{
//    std::ofstream tifFile(outputPath, std::ios::binary);
//    if (!tifFile.is_open()) {
//        std::cerr << "无法创建输出文件: " << outputPath << std::endl;
//        return;
//    }
//
//    // 编写TIFF文件头
//    const int width = image.cols;
//    const int height = image.rows;
//    const int channels = image.channels();
//    const int bitsPerSample = 8;
//    const int bytesPerPixel = channels;
//
//    // TIFF头
//    tifFile << "II" << char(0x2A) << char(0) << char(0) << char(0);
//    tifFile.write(reinterpret_cast<const char*>(&width), 2);
//    tifFile.write(reinterpret_cast<const char*>(&height), 2);
//
//    // 后续可以根据需要添加完整的TIFF元数据
//    // 这里简化为直接写入图像数据
//
//    // 写入图像数据
//    for (int y = 0; y < height; y++) {
//        for (int x = 0; x < width; x++) {
//            cv::Vec3b pixel = image.at<cv::Vec3b>(y, x);
//            tifFile.write(reinterpret_cast<const char*>(&pixel[0]), bytesPerPixel);
//        }
//    }
//
//    tifFile.close();
//}
//
//void ImageRegistration::warpImageDirect(
//    const std::string& outputPath,
//    const cv::Mat& originalImage,
//    int customWidth,
//    int customHeight)
//{
//    // 计算变换范围
//    computeTransformedImageRange(originalImage.cols, originalImage.rows);
//
//    // 设置输出尺寸
//    int warpedWidth, warpedHeight;
//    if (customWidth > 0 && customHeight > 0) {
//        warpedWidth = customWidth;
//        warpedHeight = customHeight;
//    }
//    else {
//        // 添加10%的安全边界
//        double borderX = (maxX - minX) * 0.1;
//        double borderY = (maxY - minY) * 0.1;
//        warpedWidth = static_cast<int>(maxX - minX + borderX);
//        warpedHeight = static_cast<int>(maxY - minY + borderY);
//    }
//
//    // 创建输出图像
//    cv::Mat warpedImage(warpedHeight, warpedWidth, originalImage.type(), cv::Scalar(0, 0, 0));
//
//    // 计算像元大小
//    double pixelSizeX = (maxX - minX) / warpedWidth;
//    double pixelSizeY = (maxY - minY) / warpedHeight;
//
//    // 统计信息
//    int validPixels = 0;
//    int outOfBoundPixels = 0;
//
//    for (int y = 0; y < warpedHeight; y++) {
//        for (int x = 0; x < warpedWidth; x++) {
//            // 计算目标坐标
//            double worldX = minX + x * pixelSizeX;
//            double worldY = minY + y * pixelSizeY;
//
//            // 计算源坐标
//            auto [srcX, srcY] = polynomialSecondInverseTransform(worldX, worldY, 1e-8, 30);
//
//            // 检查边界
//            if (srcX < 0 || srcX >= originalImage.cols ||
//                srcY < 0 || srcY >= originalImage.rows) {
//                outOfBoundPixels++;
//                continue;
//            }
//
//            // 双线性插值获取像素值
//            Vec3b pixel;
//            try {
//                pixel = inter_linear(srcY, srcX, originalImage);
//                warpedImage.at<Vec3b>(y, x) = pixel;
//                validPixels++;
//            }
//            catch (const cv::Exception& e) {
//                // 插值错误时留空
//            }
//        }
//    }
//
//    // 保存图像
//    bool saved = cv::imwrite(outputPath, warpedImage);
//    if (!saved) {
//        // 如果OpenCV保存失败，尝试直接写入TIFF格式
//        saveGeoTIFF(outputPath, warpedImage, minX, maxY, pixelSizeX, pixelSizeY);
//    }
//
//    // 输出统计信息
//    std::cout << "重采样完成: "
//        << "有效像素 " << validPixels << " ("
//        << static_cast<double>(validPixels) * 100 / (warpedWidth * warpedHeight)
//        << "%), "
//        << "边界外 " << outOfBoundPixels << " 像素"
//        << std::endl;
//}
//
//void ImageRegistration::warpAndSaveImage(const std::string& outputPath,
//        const cv::Mat& originalImage,
//        int customWidth,
//        int customHeight)
//    {
//        computeTransformedImageRange(originalImage.cols, originalImage.rows);
//    
//        // 设置输出尺寸
//        int warpedWidth, warpedHeight;
//        if (customWidth > 0 && customHeight > 0) {
//            warpedWidth = customWidth;
//            warpedHeight = customHeight;
//        }
//        else {
//            warpedWidth = static_cast<int>(std::ceil(maxX - minX));
//            warpedHeight = static_cast<int>(std::ceil(maxY - minY));
//        }
//        // 计算坐标映射关系
//        double scaleX = (maxX - minX) / warpedWidth;
//        double scaleY = (maxY - minY) / warpedHeight;
//        // 关键修改1：创建与原始图像相同类型的输出图像
//        cv::Mat warpedImage(warpedHeight, warpedWidth, originalImage.type());
//        // 创建验证图像（用于调试）
//        cv::Mat debugImage(warpedHeight, warpedWidth, CV_8UC3, cv::Scalar(0, 0, 0));
//    
//        // 统计信息
//        int validPixels = 0;
//        int outOfBoundPixels = 0;
//        int interpolationErrors = 0;
//    
//        for (int i = 0; i < warpedHeight; ++i) {
//            for (int j = 0; j < warpedWidth; ++j) {
//                try {
//                    // 计算世界坐标
//                    double worldX = minX + (j + 0.5) * scaleX;
//                    double worldY = minY + (i + 0.5) * scaleY;
//    
//                    // 关键修改2：使用更高精度的逆变换（增加迭代次数和容差）
//                    auto [origX, origY] = polynomialSecondInverseTransform(worldX, worldY, 1e-8, 50);
//    
//                    // 检查边界
//                    bool outOfBounds = (origX < 0 || origX >= originalImage.cols ||
//                        origY < 0 || origY >= originalImage.rows);
//    
//                    if (outOfBounds) {
//                        // 标记红色边界外像素（调试用）
//                        debugImage.at<cv::Vec3b>(i, j) = cv::Vec3b(0, 0, 255);
//                        outOfBoundPixels++;
//                        continue;
//                    }
//    
//                    // 关键修改3：使用模板化的插值函数处理不同类型图像
//                    if (originalImage.type() == CV_16UC3) {
//                        cv::Vec3w pixel = interpolate<cv::Vec3w>(origY, origX, originalImage);
//                        warpedImage.at<cv::Vec3w>(i, j) = pixel;
//                    }
//                    else if (originalImage.type() == CV_16UC1) {
//                        ushort pixel = interpolate<ushort>(origY, origX, originalImage);
//                        warpedImage.at<ushort>(i, j) = pixel;
//                    }
//                    else if (originalImage.type() == CV_8UC3) {
//                        cv::Vec3b pixel = interpolate<cv::Vec3b>(origY, origX, originalImage);
//                        warpedImage.at<cv::Vec3b>(i, j) = pixel;
//                    }
//                    else {
//                        // 默认处理
//                        cv::Vec3b pixel = interpolate<cv::Vec3b>(origY, origX, originalImage);
//                        warpedImage.at<cv::Vec3b>(i, j) = pixel;
//                    }
//    
//                    validPixels++;
//    
//                    // 在调试图像上标记绿色有效像素
//                    debugImage.at<cv::Vec3b>(i, j) = cv::Vec3b(0, 255, 0);
//                }
//                catch (const std::exception& e) {
//                    // 标记蓝色插值错误像素
//                    debugImage.at<cv::Vec3b>(i, j) = cv::Vec3b(255, 0, 0);
//                    interpolationErrors++;
//                }
//            }
//        }
//    
//        // 输出统计信息
//        double totalPixels = warpedWidth * warpedHeight;
//        double validPercentage = (validPixels * 100.0) / totalPixels;
//    
//        std::cout << "重采样统计: " << std::endl;
//        std::cout << "  总像素: " << totalPixels << std::endl;
//        std::cout << "  有效像素: " << validPixels << " (" << validPercentage << "%)" << std::endl;
//        std::cout << "  边界外像素: " << outOfBoundPixels << std::endl;
//        std::cout << "  插值错误像素: " << interpolationErrors << std::endl;
//    
//        // 保存调试图像
//        cv::imwrite("debug_image.png", debugImage);
//    
//        // 保存重采样图像
//        bool saved = false;
//        try {
//            saved = cv::imwrite(outputPath, warpedImage);
//        }
//        catch (const cv::Exception& e) {
//            std::cerr << "图像保存错误: " << e.what() << std::endl;
//        }
//    
//        if (!saved) {
//            // 尝试转换后保存
//            cv::Mat convertedImage;
//            if (warpedImage.depth() == CV_16U) {
//                warpedImage.convertTo(convertedImage, CV_8U, 1.0 / 256.0);
//                cv::imwrite(outputPath, convertedImage);
//                std::cout << "已将16位图像转换为8位并保存" << std::endl;
//            }
//            else {
//                std::cerr << "图像保存失败，请检查路径和权限" << std::endl;
//            }
//        }
//    }
//
///*void warpAndSaveImage(const std::string& outputPath,
//        const cv::Mat& originalImage,
//        int customWidth,
//        int customHeight);
//    template <typename T>T interpolate(double y, double x, const cv::Mat& img) const;
//    void warpAndSaveImageGDAL(
//        const std::string& outputPath,
//        const std::string& inputImagePath,
//        int customWidth,
//        int customHeight);
//    void warpImageDirect(
//        const std::string& outputPath,
//        const cv::Mat& originalImage,
//        int customWidth,
//        int customHeight);
//    void saveGeoTIFF(
//        const std::string& outputPath,
//        const cv::Mat& image,
//        double minX,
//        double minY,
//        double pixelSizeX,
//        double pixelSizeY);*/
//        void computeTransformedImageRange(double imageWidth, double imageHeight);
//        void warpAndSaveImage(const std::string& outputPath, const cv::Mat& originalImage);
//    Vec3b inter_linear(double y, double x, const cv::Mat& img) const;
//
//
//void ImageRegistration::polynomialSecondInv() {
//    const int n = points.size();
//
//    // 1. 数据归一化
//    double minX = points[0].X, maxX = points[0].X;
//    double minY = points[0].Y, maxY = points[0].Y;
//    for (const auto& pt : points) {
//        minX = std::min(minX, pt.X);
//        maxX = std::max(maxX, pt.X);
//        minY = std::min(minY, pt.Y);
//        maxY = std::max(maxY, pt.Y);
//    }
//    double meanX = (minX + maxX) * 0.5;
//    double meanY = (minY + maxY) * 0.5;
//    double rangeX = std::max(maxX - minX, 1.0);
//    double rangeY = std::max(maxY - minY, 1.0);
//
//    // 2. 构建正规方程
//    double A[6][6] = { {0} };
//    double Bx[6] = { 0 }, By[6] = { 0 };
//
//    for (const auto& pt : points) {
//        double u = (pt.X - meanX) / rangeX;
//        double v = (pt.Y - meanY) / rangeY;
//
//        double terms[6];
//        computeTerms(u, v, terms);
//
//        for (int i = 0; i < 6; ++i) {
//            Bx[i] += terms[i] * pt.x;
//            By[i] += terms[i] * pt.y;
//            for (int j = 0; j < 6; ++j) {
//                A[i][j] += terms[i] * terms[j];
//            }
//        }
//    }
//
//    // 3. 求解系数
//    double coeffX[6], coeffY[6];
//    solveQR(A, Bx, coeffX);
//    solveQR(A, By, coeffY);
//
//    // 4. 系数逆变换 (修复：使用函数正确返回结果)
//    double origCoeffX[6];
//    double origCoeffY[6];
//    transformCoeff(coeffX, origCoeffX, meanX, meanY, rangeX, rangeY);
//    transformCoeff(coeffY, origCoeffY, meanX, meanY, rangeX, rangeY);
//
//    // 5. 存储结果
//    aInv.assign(origCoeffX, origCoeffX + 6);
//    bInv.assign(origCoeffY, origCoeffY + 6);
//
//}
//
//pair<double, double> ImageRegistration::polynomialSecondTransformInv(double x, double y)const {
//    double terms[6] = { 1, x, y, x * x, x * y, y * y };
//    double X = 0.0, Y = 0.0;
//    for (int i = 0; i < 6; ++i) {
//        X += aInv[i] * terms[i];
//        Y += bInv[i] * terms[i];
//    }
//    return { X, Y };
//}
//
//
//
//// 双线性插值（支持任意波段）
//vector<uchar> ImageRegistration::bilinearInterpolate(const Mat& img, double x, double y) {
//    int channels = img.channels();
//    vector<uchar> result(channels, 0);
//
//    // 检查是否在图像范围内
//    if (x < 0 || y < 0 || x > img.cols - 1 || y > img.rows - 1) {
//        return result;
//    }
//
//    // 计算四个相邻像素坐标
//    int x1 = static_cast<int>(x);
//    int y1 = static_cast<int>(y);
//    int x2 = min(x1 + 1, img.cols - 1); // 防止右边界越界
//    int y2 = min(y1 + 1, img.rows - 1); // 防止下边界越界
//
//    // 计算小数部分
//    double dx = x - x1;
//    double dy = y - y1;
//
//    // 用于安全获取像素值的lambda函数
//    auto getPixel = [&](int row, int col, int c) {
//        // 多波段图像访问：行指针 + 列偏移*通道数 + 通道索引
//        return img.ptr<uchar>(row)[col * channels + c];
//    };
//
//    // 对每个通道进行插值
//    for (int c = 0; c < channels; ++c) {
//        // 双线性插值公式
//        double val =
//            (1 - dx) * (1 - dy) * getPixel(y1, x1, c) +
//            dx * (1 - dy) * getPixel(y1, x2, c) +
//            (1 - dx) * dy * getPixel(y2, x1, c) +
//            dx * dy * getPixel(y2, x2, c);
//
//        // 四舍五入并转换为uchar
//        result[c] = static_cast<uchar>(min(max(val + 0.5, 0.0), 255.0));
//    }
//    return result;
//}
//
//// 几何配准重采样主函数
//void ImageRegistration::geometricResample(const Mat& inputImage, const string& outputPath, double pixelSize) {
//    // 1. 计算变换后的图像范围
//    computeTransformedImageRange(inputImage.cols, inputImage.rows);//卫星影像
//
//    cout << "卫星影像变换后的范围: ["
//        << minX << ", " << maxX << "] x ["
//        << minY << ", " << maxY << "]" << endl;
//
//
//    // 2. 计算输出图像的尺寸
//    int outputWidth = static_cast<int>(ceil((maxX - minX) / pixelSize));
//    int outputHeight = static_cast<int>(ceil((maxY - minY) / pixelSize));
//
//    cout << "Output image dimensions: " << outputWidth << " x " << outputHeight << endl;
//    cout << "Pixel size: " << pixelSize << " units" << endl;
//    cout << "Number of channels: " << inputImage.channels() << endl;
//
//    // 3. 创建输出图像（与输入相同类型和通道数）
//    Mat outputImage(outputHeight, outputWidth, inputImage.type());
//
//    // 4. 处理每个输出像素
//    int channels = inputImage.channels();
//    for (int y = 0; y < outputHeight; y++) {
//        // 获取当前输出行的指针
//        uchar* outputRow = outputImage.ptr<uchar>(y);
//
//        for (int x = 0; x < outputWidth; x++) {
//            // 计算输出像素对应的世界坐标
//            double worldX = minX + (x + 0.5) * pixelSize; // 使用像素中心
//            double worldY = minY + (y + 0.5) * pixelSize; // 使用像素中心
//
//            // 执行逆变换获取源图像坐标
//            auto [srcX, srcY] = polynomialSecondInverseTransform(worldX, worldY,1e-5,50);
//
//            // 执行双线性插值
//            vector<uchar> pixelValues = bilinearInterpolate(inputImage, srcX, srcY);
//
//            // 计算在输出行中的位置
//            int outputPos = x * channels;
//
//            // 将插值结果写入输出图像
//            for (int c = 0; c < channels; c++) {
//                if (c < pixelValues.size()) {
//                    outputRow[outputPos + c] = pixelValues[c];
//                }
//                else {
//                    outputRow[outputPos + c] = 0; // 通道缺失时补0
//                }
//            }
//        }
//
//        // 显示进度（每10行或完成时显示）
//        if (y % 10 == 0 || y == outputHeight - 1) {
//            cout << "Processing: " << (y + 1) << "/" << outputHeight << " rows ("
//                << fixed << setprecision(1) << (100.0 * (y + 1) / outputHeight)
//                << "%)" << "\r" << flush;
//        }
//    }
//    cout << endl; // 完成进度显示后换行
//
//    // 5. 保存输出图像
//    vector<int> compression_params;
//    compression_params.push_back(IMWRITE_TIFF_COMPRESSION);
//    compression_params.push_back(1); // 使用LZW压缩减小文件大小
//
//    if (!imwrite(outputPath, outputImage, compression_params)) {
//        cerr << "Error: Failed to write output image to " << outputPath << endl;
//    }
//    else {
//        cout << "Resampled image saved to: " << outputPath << endl;
//        cout << "Output size: " << outputImage.cols << "x" << outputImage.rows
//            << " pixels" << endl;
//    }
//}
//
//
//void ImageRegistration::geometricResampleGDAL(const string& inputPath, const string& outputPath, double pixelSize) {
//    // 初始化GDAL
//    GDALAllRegister();
//
//    // 1. 打开输入图像
//    GDALDataset* poSrcDS = (GDALDataset*)GDALOpen(inputPath.c_str(), GA_ReadOnly);
//    if (!poSrcDS) {
//        cerr << "无法打开输入图像: " << inputPath << endl;
//        return;
//    }
//
//    // 获取输入图像信息
//    int srcWidth = poSrcDS->GetRasterXSize();
//    int srcHeight = poSrcDS->GetRasterYSize();
//    int nBands = poSrcDS->GetRasterCount();
//    GDALDataType dataType = poSrcDS->GetRasterBand(1)->GetRasterDataType();
//
//    // 计算数据类型大小（字节）
//    int dataTypeSize = GDALGetDataTypeSize(dataType) / 8;
//
//    // 2. 计算变换后的图像范围
//    computeTransformedImageRange(srcWidth, srcHeight);
//
//    cout << "卫星影像变换后的范围: ["
//        << minX << ", " << maxX << "] x ["
//        << minY << ", " << maxY << "]" << endl;
//
//    // 3. 计算输出图像尺寸
//    int outputWidth = static_cast<int>(ceil((maxX - minX) / pixelSize));
//    int outputHeight = static_cast<int>(ceil((maxY - minY) / pixelSize));
//
//    cout << "输出图像尺寸: " << outputWidth << " x " << outputHeight << endl;
//    cout << "像素大小: " << pixelSize << " 单位" << endl;
//    cout << "波段数量: " << nBands << endl;
//
//    // 4. 创建输出数据集
//    GDALDriver* poDriver = GetGDALDriverManager()->GetDriverByName("GTiff");
//    if (!poDriver) {
//        cerr << "GTiff驱动不可用" << endl;
//        GDALClose(poSrcDS);
//        return;
//    }
//
//    // 设置创建选项
//    char** papszOptions = NULL;
//    papszOptions = CSLSetNameValue(papszOptions, "COMPRESS", "LZW");
//    papszOptions = CSLSetNameValue(papszOptions, "PREDICTOR", "2");
//    papszOptions = CSLSetNameValue(papszOptions, "TILED", "YES");
//
//    GDALDataset* poDstDS = poDriver->Create(
//        outputPath.c_str(),
//        outputWidth,
//        outputHeight,
//        nBands,
//        dataType,
//        papszOptions
//    );
//
//    if (!poDstDS) {
//        cerr << "无法创建输出图像: " << outputPath << endl;
//        GDALClose(poSrcDS);
//        return;
//    }
//
//    // 5. 设置地理变换和投影
//    double adfGeoTransform[6] = {
//        minX,        // 左上角X坐标
//        pixelSize,   // X方向像素大小
//        0,           // 旋转系数
//        maxY,        // 左上角Y坐标
//        0,           // 旋转系数
//        -pixelSize   // Y方向像素大小（负值）
//    };
//    poDstDS->SetGeoTransform(adfGeoTransform);
//
//    // 复制投影信息
//    const char* pszSrcProjection = poSrcDS->GetProjectionRef();
//    if (pszSrcProjection && strlen(pszSrcProjection) > 0) {
//        poDstDS->SetProjection(pszSrcProjection);
//    }
//
//    // 6. 为每个波段分配缓冲区
//    vector<GByte*> bandBuffers(nBands);
//    for (int b = 0; b < nBands; ++b) {
//        bandBuffers[b] = new GByte[outputWidth * dataTypeSize];
//    }
//
//    // 7. 处理每个输出像素
//    for (int y = 0; y < outputHeight; y++) {
//        // 显示进度
//        if (y % 10 == 0 || y == outputHeight - 1) {
//            cout << "处理中: " << (y + 1) << "/" << outputHeight << " 行 ("
//                << fixed << setprecision(1) << (100.0 * (y + 1) / outputHeight)
//                << "%)" << "\r" << flush;
//        }
//
//        for (int x = 0; x < outputWidth; x++) {
//            // 计算世界坐标（像素中心）
//            double worldX = minX + (x + 0.5) * pixelSize;
//            double worldY = maxY - (y + 0.5) * pixelSize;  // Y轴翻转
//
//            // 执行逆变换
//            auto [srcX, srcY] = polynomialSecondInverseTransform(worldX, worldY, 1e-5, 50);
//
//            // 处理每个波段
//            for (int b = 0; b < nBands; b++) {
//                GDALRasterBand* poBand = poSrcDS->GetRasterBand(b + 1);
//                double val = 0.0;
//
//                // 边界内进行插值
//                if (srcX >= 0 && srcY >= 0 && srcX < srcWidth && srcY < srcHeight) {
//                    // 双线性插值
//                    int x1 = static_cast<int>(srcX);
//                    int y1 = static_cast<int>(srcY);
//                    int x2 = min(x1 + 1, srcWidth - 1);
//                    int y2 = min(y1 + 1, srcHeight - 1);
//
//                    double dx = srcX - x1;
//                    double dy = srcY - y1;
//
//                    double v11, v12, v21, v22;
//                    poBand->RasterIO(GF_Read, x1, y1, 1, 1, &v11, 1, 1, GDT_Float64, 0, 0);
//                    poBand->RasterIO(GF_Read, x2, y1, 1, 1, &v12, 1, 1, GDT_Float64, 0, 0);
//                    poBand->RasterIO(GF_Read, x1, y2, 1, 1, &v21, 1, 1, GDT_Float64, 0, 0);
//                    poBand->RasterIO(GF_Read, x2, y2, 1, 1, &v22, 1, 1, GDT_Float64, 0, 0);
//
//                    val = (1 - dx) * (1 - dy) * v11 +
//                        dx * (1 - dy) * v12 +
//                        (1 - dx) * dy * v21 +
//                        dx * dy * v22;
//                }
//
//                // 计算缓冲区偏移
//                int offset = x * dataTypeSize;
//
//                // 根据数据类型写入
//                switch (dataType) {
//                case GDT_Byte:
//                    *reinterpret_cast<GByte*>(&bandBuffers[b][offset]) =
//                        static_cast<GByte>(min(max(val + 0.5, 0.0), 255.0));
//                    break;
//                case GDT_UInt16:
//                    *reinterpret_cast<GUInt16*>(&bandBuffers[b][offset]) =
//                        static_cast<GUInt16>(min(max(val + 0.5, 0.0), 65535.0));
//                    break;
//                case GDT_Int16:
//                    *reinterpret_cast<GInt16*>(&bandBuffers[b][offset]) =
//                        static_cast<GInt16>(min(max(val + 0.5, -32768.0), 32767.0));
//                    break;
//                case GDT_Float32:
//                    *reinterpret_cast<float*>(&bandBuffers[b][offset]) = static_cast<float>(val);
//                    break;
//                case GDT_Float64:
//                    *reinterpret_cast<double*>(&bandBuffers[b][offset]) = val;
//                    break;
//                default: // 默认按Byte处理
//                    *reinterpret_cast<GByte*>(&bandBuffers[b][offset]) =
//                        static_cast<GByte>(min(max(val + 0.5, 0.0), 255.0));
//                }
//            }
//        }
//
//        // 写入输出图像
//        for (int b = 0; b < nBands; b++) {
//            poDstDS->GetRasterBand(b + 1)->RasterIO(
//                GF_Write,
//                0, y,
//                outputWidth, 1,
//                bandBuffers[b],
//                outputWidth, 1,
//                dataType,
//                0, 0
//            );
//        }
//    }
//    cout << endl;
//
//
//
//    // ======== 新增部分：生成 TFW 文件 ========
//    // 1. 从输出数据集中获取地理变换参数
//    double gt[6];
//    poDstDS->GetGeoTransform(gt);
//
//    // 2. 创建 TFW 文件路径（替换原文件扩展名为 .tfw）
//    string tfwPath = outputPath;
//    size_t dotPos = tfwPath.find_last_of('.');
//    if (dotPos != string::npos) {
//        tfwPath.replace(dotPos + 1, string::npos, "tfw");
//    }
//    else {
//        tfwPath += ".tfw";
//    }
//
//    // 3. 写入 TFW 文件
//    ofstream tfwFile(tfwPath);
//    if (tfwFile.is_open()) {
//        tfwFile << fixed << setprecision(10);
//        tfwFile << gt[1] << endl;    // X方向像素大小（像素宽度）
//        tfwFile << gt[2] << endl;    // 旋转参数（通常为0）
//        tfwFile << gt[4] << endl;    // 旋转参数（通常为0）
//        tfwFile << gt[5] << endl;    // Y方向像素大小（负值，像素高度）
//        tfwFile << gt[0] + gt[1] * 0.5 << endl; // 左上角像元中心X坐标
//        tfwFile << gt[3] + gt[5] * 0.5 << endl; // 左上角像元中心Y坐标
//        tfwFile.close();
//        cout << "已生成TFW文件: " << tfwPath << endl;
//    }
//    else {
//        cerr << "警告：无法创建TFW文件: " << tfwPath << endl;
//    }
//
//
//    // 8. 清理资源
//    for (int b = 0; b < nBands; b++) {
//        delete[] bandBuffers[b];
//    }
//
//    GDALClose(poSrcDS);
//    GDALClose(poDstDS);
//    CSLDestroy(papszOptions);
//
//    cout << "重采样图像已保存: " << outputPath << endl;
//    cout << "输出尺寸: " << outputWidth << "x" << outputHeight << " 像素" << endl;
//}
//
//void ImageRegistration::geometricResampleGDALtfw(const string& inputPath,
//    const string& outputPath,
//    double pixelSize,
//    const string& baseMapPath)
//{
//    // 初始化GDAL
//    GDALAllRegister();
//
//    // 1. 打开底图（参考图像）获取地理信息
//    GDALDataset* poBaseDS = (GDALDataset*)GDALOpen(baseMapPath.c_str(), GA_ReadOnly);
//    if (!poBaseDS) {
//        cerr << "无法打开底图图像: " << baseMapPath << endl;
//        return;
//    }
//
//    // 获取底图的地理变换参数
//    double baseGeoTransform[6];
//    if (poBaseDS->GetGeoTransform(baseGeoTransform) != CE_None) {
//        cerr << "底图缺少地理变换信息" << endl;
//        GDALClose(poBaseDS);
//        return;
//    }
//
//    // 获取底图的投影信息
//    const char* baseProjection = poBaseDS->GetProjectionRef();
//
//    // 2. 打开输入图像
//    GDALDataset* poSrcDS = (GDALDataset*)GDALOpen(inputPath.c_str(), GA_ReadOnly);
//    if (!poSrcDS) {
//        cerr << "无法打开输入图像: " << inputPath << endl;
//        GDALClose(poBaseDS);
//        return;
//    }
//
//    // 获取输入图像信息
//    int srcWidth = poSrcDS->GetRasterXSize();
//    int srcHeight = poSrcDS->GetRasterYSize();
//    int nBands = poSrcDS->GetRasterCount();
//    GDALDataType dataType = poSrcDS->GetRasterBand(1)->GetRasterDataType();
//    int dataTypeSize = GDALGetDataTypeSize(dataType) / 8;
//
//    // 3. 计算变换后的图像范围
//    computeTransformedImageRange(srcWidth, srcHeight);
//
//    cout << "卫星影像变换后的范围: ["
//        << minX << ", " << maxX << "] x ["
//        << minY << ", " << maxY << "]" << endl;
//
//    // 4. 计算输出图像尺寸
//    int outputWidth = static_cast<int>(ceil((maxX - minX) / pixelSize));
//    int outputHeight = static_cast<int>(ceil((maxY - minY) / pixelSize));
//
//    cout << "输出图像尺寸: " << outputWidth << " x " << outputHeight << endl;
//    cout << "像素大小: " << pixelSize << " 单位" << endl;
//    cout << "波段数量: " << nBands << endl;
//
//    // 5. 创建输出数据集
//    GDALDriver* poDriver = GetGDALDriverManager()->GetDriverByName("GTiff");
//    if (!poDriver) {
//        cerr << "GTiff驱动不可用" << endl;
//        GDALClose(poSrcDS);
//        GDALClose(poBaseDS);
//        return;
//    }
//
//    char** papszOptions = NULL;
//    papszOptions = CSLSetNameValue(papszOptions, "COMPRESS", "LZW");
//    papszOptions = CSLSetNameValue(papszOptions, "PREDICTOR", "2");
//    papszOptions = CSLSetNameValue(papszOptions, "TILED", "YES");
//
//    GDALDataset* poDstDS = poDriver->Create(
//        outputPath.c_str(),
//        outputWidth,
//        outputHeight,
//        nBands,
//        dataType,
//        papszOptions
//    );
//
//    if (!poDstDS) {
//        cerr << "无法创建输出图像: " << outputPath << endl;
//        GDALClose(poSrcDS);
//        GDALClose(poBaseDS);
//        return;
//    }
//
//    // 6. 设置地理变换和投影（基于底图坐标系）
//    //double dstGeoTransform[6] = {
//    //    baseGeoTransform[0],  // 左上角X坐标（使用底图）
//    //    pixelSize,             // X方向像素大小
//    //    0,                    // 旋转系数（无旋转）
//    //    baseGeoTransform[3],  // 左上角Y坐标（使用底图）
//    //    0,                    // 旋转系数（无旋转）
//    //    -pixelSize           // Y方向像素大小（负值）
//    //};
//    double dstGeoTransform[6] = {
//     minX,  // 左上角X坐标（使用底图）
//     pixelSize,             // X方向像素大小
//     0,                    // 旋转系数（无旋转）
//     minY,  // 左上角Y坐标（使用底图）
//     0,                    // 旋转系数（无旋转）
//     -pixelSize           // Y方向像素大小（负值）
//    };
//
//    poDstDS->SetGeoTransform(dstGeoTransform);
//
//    if (baseProjection && strlen(baseProjection) > 0) {
//        poDstDS->SetProjection(baseProjection);
//    }
//
//    // 7. 为每个波段分配缓冲区
//    vector<GByte*> bandBuffers(nBands);
//    for (int b = 0; b < nBands; ++b) {
//        bandBuffers[b] = new GByte[outputWidth * dataTypeSize];
//    }
//
//    // 8. 处理每个输出像素
//    for (int y = 0; y < outputHeight; y++) {
//        // 显示进度
//        if (y % 10 == 0 || y == outputHeight - 1) {
//            cout << "处理中: " << (y + 1) << "/" << outputHeight << " 行 ("
//                << fixed << setprecision(1) << (100.0 * (y + 1) / outputHeight)
//                << "%)" << "\r" << flush;
//        }
//
//        for (int x = 0; x < outputWidth; x++) {
//            // 计算世界坐标（像素中心）
//            double worldX = minX + (x + 0.5) * pixelSize;
//            double worldY = maxY - (y + 0.5) * pixelSize;  // Y轴翻转
//
//            // 执行逆变换
//            auto [srcX, srcY] = polynomialSecondInverseTransform(worldX, worldY, 1e-5, 50);
//
//            // 处理每个波段
//            for (int b = 0; b < nBands; b++) {
//                GDALRasterBand* poBand = poSrcDS->GetRasterBand(b + 1);
//                double val = 0.0;
//
//                // 边界内进行插值
//                if (srcX >= 0 && srcY >= 0 && srcX < srcWidth && srcY < srcHeight) {
//                    // 双线性插值
//                    int x1 = static_cast<int>(srcX);
//                    int y1 = static_cast<int>(srcY);
//                    int x2 = min(x1 + 1, srcWidth - 1);
//                    int y2 = min(y1 + 1, srcHeight - 1);
//
//                    double dx = srcX - x1;
//                    double dy = srcY - y1;
//
//                    double v11, v12, v21, v22;
//                    poBand->RasterIO(GF_Read, x1, y1, 1, 1, &v11, 1, 1, GDT_Float64, 0, 0);
//                    poBand->RasterIO(GF_Read, x2, y1, 1, 1, &v12, 1, 1, GDT_Float64, 0, 0);
//                    poBand->RasterIO(GF_Read, x1, y2, 1, 1, &v21, 1, 1, GDT_Float64, 0, 0);
//                    poBand->RasterIO(GF_Read, x2, y2, 1, 1, &v22, 1, 1, GDT_Float64, 0, 0);
//
//                    val = (1 - dx) * (1 - dy) * v11 +
//                        dx * (1 - dy) * v12 +
//                        (1 - dx) * dy * v21 +
//                        dx * dy * v22;
//                }
//
//                // 计算缓冲区偏移
//                int offset = x * dataTypeSize;
//
//                // 根据数据类型写入
//                switch (dataType) {
//                case GDT_Byte:
//                    *reinterpret_cast<GByte*>(&bandBuffers[b][offset]) =
//                        static_cast<GByte>(min(max(val + 0.5, 0.0), 255.0));
//                    break;
//                case GDT_UInt16:
//                    *reinterpret_cast<GUInt16*>(&bandBuffers[b][offset]) =
//                        static_cast<GUInt16>(min(max(val + 0.5, 0.0), 65535.0));
//                    break;
//                case GDT_Int16:
//                    *reinterpret_cast<GInt16*>(&bandBuffers[b][offset]) =
//                        static_cast<GInt16>(min(max(val + 0.5, -32768.0), 32767.0));
//                    break;
//                case GDT_Float32:
//                    *reinterpret_cast<float*>(&bandBuffers[b][offset]) = static_cast<float>(val);
//                    break;
//                case GDT_Float64:
//                    *reinterpret_cast<double*>(&bandBuffers[b][offset]) = val;
//                    break;
//                default:
//                    *reinterpret_cast<GByte*>(&bandBuffers[b][offset]) =
//                        static_cast<GByte>(min(max(val + 0.5, 0.0), 255.0));
//                }
//            }
//        }
//
//        // 写入输出图像
//        for (int b = 0; b < nBands; b++) {
//            poDstDS->GetRasterBand(b + 1)->RasterIO(
//                GF_Write,
//                0, y,
//                outputWidth, 1,
//                bandBuffers[b],
//                outputWidth, 1,
//                dataType,
//                0, 0
//            );
//        }
//    }
//    cout << endl;
//
//    // 9. 创建TFW文件
//    string tfwPath = outputPath;
//    size_t dotPos = tfwPath.find_last_of('.');
//    if (dotPos != string::npos) {
//        tfwPath.replace(dotPos + 1, string::npos, "tfw");
//    }
//    else {
//        tfwPath += ".tfw";
//    }
//
//    ofstream tfwFile(tfwPath);
//    if (tfwFile.is_open()) {
//        tfwFile << fixed << setprecision(10);
//
//        // TFW文件格式:
//        // 1. X方向像素大小 (A)
//        // 2. 旋转参数 (B)
//        // 3. 旋转参数 (C)
//        // 4. Y方向像素大小 (D) - 通常为负值
//        // 5. 左上角X坐标 (E)
//        // 6. 左上角Y坐标 (F)
//
//        tfwFile << pixelSize << endl;      // A
//        tfwFile << 0.0 << endl;            // B - 无旋转
//        tfwFile << 0.0 << endl;            // C - 无旋转
//        tfwFile << -pixelSize << endl;     // D (负值)
//
//        // 计算左上角像素中心坐标（基于底图坐标系）
//        double topLeftX = baseGeoTransform[0] + (minX - baseGeoTransform[0]) *
//            (baseGeoTransform[1] * poBaseDS->GetRasterXSize()) /
//            (poBaseDS->GetRasterXSize() * pixelSize);
//
//        double topLeftY = baseGeoTransform[3] - (maxY - baseGeoTransform[3]) *
//            (baseGeoTransform[5] * poBaseDS->GetRasterYSize()) /
//            (poBaseDS->GetRasterYSize() * pixelSize);
//
//        // 添加半个像素偏移（像素中心坐标）
//        topLeftX += pixelSize / 2.0;
//        topLeftY += (-pixelSize) / 2.0; // Y方向负值
//        if (topLeftY > baseGeoTransform[3]) {
//            topLeftY = baseGeoTransform[3] - (baseGeoTransform[5] * outputHeight / 2.0);
//        }
//
//        tfwFile << topLeftX << endl;     // E
//        tfwFile << topLeftY << endl;     // F
//
//        tfwFile.close();
//        cout << "已生成TFW文件: " << tfwPath << endl;
//    }
//    else {
//        cerr << "警告：无法创建TFW文件: " << tfwPath << endl;
//    }
//
//    // 10. 清理资源
//    for (int b = 0; b < nBands; b++) {
//        delete[] bandBuffers[b];
//    }
//
//    GDALClose(poSrcDS);
//    GDALClose(poDstDS);
//    GDALClose(poBaseDS);
//    CSLDestroy(papszOptions);
//
//    cout << "重采样图像已保存: " << outputPath << endl;
//    cout << "TFW文件已保存: " << tfwPath << endl;
//    cout << "输出尺寸: " << outputWidth << "x" << outputHeight << " 像素" << endl;
//}
//
//void ImageRegistration::geometricResampleGDALtfw(const string& inputPath,
//    const string& outputPath,
//    double pixelSizeFactor,
//    const string& baseMapPath)
//{
//    // 初始化GDAL
//    GDALAllRegister();
//
//    // 1. 打开底图（参考图像）获取地理信息
//    GDALDataset* poBaseDS = (GDALDataset*)GDALOpen(baseMapPath.c_str(), GA_ReadOnly);
//    if (!poBaseDS) {
//        cerr << "无法打开底图图像: " << baseMapPath << endl;
//        return;
//    }
//
//    // 获取底图的地理变换参数
//    double baseGeoTransform[6];
//    if (poBaseDS->GetGeoTransform(baseGeoTransform) != CE_None) {
//        cerr << "底图缺少地理变换信息" << endl;
//        GDALClose(poBaseDS);
//        return;
//    }
//
//    // 计算底图的原始地理分辨率（地理单位/像素）
//    double baseGeoResX = fabs(baseGeoTransform[1]);
//    double baseGeoResY = fabs(baseGeoTransform[5]);
//
//    // 计算目标地理分辨率（考虑像素缩放因子）
//    double targetGeoRes = baseGeoResX * pixelSizeFactor;
//
//    // 2. 打开输入图像
//    GDALDataset* poSrcDS = (GDALDataset*)GDALOpen(inputPath.c_str(), GA_ReadOnly);
//    if (!poSrcDS) {
//        cerr << "无法打开输入图像: " << inputPath << endl;
//        GDALClose(poBaseDS);
//        return;
//    }
//
//    // 获取输入图像信息
//    int srcWidth = poSrcDS->GetRasterXSize();
//    int srcHeight = poSrcDS->GetRasterYSize();
//    int nBands = poSrcDS->GetRasterCount();
//    GDALDataType dataType = poSrcDS->GetRasterBand(1)->GetRasterDataType();
//    int dataTypeSize = GDALGetDataTypeSize(dataType) / 8;
//
//    // 3. 计算变换后的图像范围
//    computeTransformedImageRange(srcWidth, srcHeight);
//
//    cout << "卫星影像变换后的范围: ["
//        << minX << ", " << maxX << "] x ["
//        << minY << ", " << maxY << "]" << endl;
//
//    // 4. 计算输出图像尺寸（使用目标地理分辨率）
//    int outputWidth = static_cast<int>(ceil((maxX - minX) * baseGeoResX / targetGeoRes));
//    int outputHeight = static_cast<int>(ceil((maxY - minY) * baseGeoResY / targetGeoRes));
//
//    cout << "输出图像尺寸: " << outputWidth << " x " << outputHeight << " 像素" << endl;
//    cout << "目标地理分辨率: " << targetGeoRes << " 单位/像素" << endl;
//    cout << "波段数量: " << nBands << endl;
//
//    // 5. 创建输出数据集
//    GDALDriver* poDriver = GetGDALDriverManager()->GetDriverByName("GTiff");
//    if (!poDriver) {
//        cerr << "GTiff驱动不可用" << endl;
//        GDALClose(poSrcDS);
//        GDALClose(poBaseDS);
//        return;
//    }
//
//    char** papszOptions = NULL;
//    papszOptions = CSLSetNameValue(papszOptions, "COMPRESS", "LZW");
//    papszOptions = CSLSetNameValue(papszOptions, "PREDICTOR", "2");
//    papszOptions = CSLSetNameValue(papszOptions, "TILED", "YES");
//
//    GDALDataset* poDstDS = poDriver->Create(
//        outputPath.c_str(),
//        outputWidth,
//        outputHeight,
//        nBands,
//        dataType,
//        papszOptions
//    );
//
//    if (!poDstDS) {
//        cerr << "无法创建输出图像: " << outputPath << endl;
//        GDALClose(poSrcDS);
//        GDALClose(poBaseDS);
//        return;
//    }
//
//    // 6. 计算配准后的左上角地理坐标
//    double dstTopLeftX = baseGeoTransform[0] + minX * baseGeoTransform[1];
//    double dstTopLeftY = baseGeoTransform[3] + maxY * baseGeoTransform[5];
//
//    // 设置目标地理变换参数
//    double dstGeoTransform[6] = {
//        dstTopLeftX,          // 左上角X坐标（根据配准结果计算）
//        targetGeoRes,          // X方向地理分辨率
//        0,                     // 旋转系数（无旋转）
//        dstTopLeftY,          // 左上角Y坐标（根据配准结果计算）
//        0,                     // 旋转系数（无旋转）
//        -targetGeoRes          // Y方向地理分辨率（负值）
//    };
//    poDstDS->SetGeoTransform(dstGeoTransform);
//
//    // 设置投影信息（复制底图）
//    const char* baseProjection = poBaseDS->GetProjectionRef();
//    if (baseProjection && strlen(baseProjection) > 0) {
//        poDstDS->SetProjection(baseProjection);
//    }
//
//    // 7. 为每个波段分配缓冲区
//    vector<GByte*> bandBuffers(nBands);
//    for (int b = 0; b < nBands; ++b) {
//        bandBuffers[b] = new GByte[outputWidth * dataTypeSize];
//    }
//
//    // 8. 处理每个输出像素
//    for (int y = 0; y < outputHeight; y++) {
//        // 显示进度
//        if (y % 10 == 0 || y == outputHeight - 1) {
//            cout << "处理中: " << (y + 1) << "/" << outputHeight << " 行 ("
//                << fixed << setprecision(1) << (100.0 * (y + 1) / outputHeight)
//                << "%)" << "\r" << flush;
//        }
//
//        for (int x = 0; x < outputWidth; x++) {
//            // 计算世界坐标（像素中心） - 使用目标地理分辨率
//            double worldX = minX + (x + 0.5) * (targetGeoRes / baseGeoResX);
//            double worldY = maxY - (y + 0.5) * (targetGeoRes / baseGeoResY); // Y轴翻转
//
//            // 执行逆变换
//            auto [srcX, srcY] = polynomialSecondInverseTransform(worldX, worldY, 1e-5, 50);
//
//            // 处理每个波段
//            for (int b = 0; b < nBands; b++) {
//                GDALRasterBand* poBand = poSrcDS->GetRasterBand(b + 1);
//                double val = 0.0;
//
//                // 边界内进行插值
//                if (srcX >= 0 && srcY >= 0 && srcX < srcWidth && srcY < srcHeight) {
//                    // 双线性插值
//                    int x1 = static_cast<int>(srcX);
//                    int y1 = static_cast<int>(srcY);
//                    int x2 = min(x1 + 1, srcWidth - 1);
//                    int y2 = min(y1 + 1, srcHeight - 1);
//
//                    double dx = srcX - x1;
//                    double dy = srcY - y1;
//
//                    double v11, v12, v21, v22;
//                    poBand->RasterIO(GF_Read, x1, y1, 1, 1, &v11, 1, 1, GDT_Float64, 0, 0);
//                    poBand->RasterIO(GF_Read, x2, y1, 1, 1, &v12, 1, 1, GDT_Float64, 0, 0);
//                    poBand->RasterIO(GF_Read, x1, y2, 1, 1, &v21, 1, 1, GDT_Float64, 0, 0);
//                    poBand->RasterIO(GF_Read, x2, y2, 1, 1, &v22, 1, 1, GDT_Float64, 0, 0);
//
//                    val = (1 - dx) * (1 - dy) * v11 +
//                        dx * (1 - dy) * v12 +
//                        (1 - dx) * dy * v21 +
//                        dx * dy * v22;
//                }
//
//                // 计算缓冲区偏移
//                int offset = x * dataTypeSize;
//
//                // 根据数据类型写入
//                switch (dataType) {
//                case GDT_Byte:
//                    *reinterpret_cast<GByte*>(&bandBuffers[b][offset]) =
//                        static_cast<GByte>(min(max(val + 0.5, 0.0), 255.0));
//                    break;
//                case GDT_UInt16:
//                    *reinterpret_cast<GUInt16*>(&bandBuffers[b][offset]) =
//                        static_cast<GUInt16>(min(max(val + 0.5, 0.0), 65535.0));
//                    break;
//                case GDT_Int16:
//                    *reinterpret_cast<GInt16*>(&bandBuffers[b][offset]) =
//                        static_cast<GInt16>(min(max(val + 0.5, -32768.0), 32767.0));
//                    break;
//                case GDT_Float32:
//                    *reinterpret_cast<float*>(&bandBuffers[b][offset]) = static_cast<float>(val);
//                    break;
//                case GDT_Float64:
//                    *reinterpret_cast<double*>(&bandBuffers[b][offset]) = val;
//                    break;
//                default:
//                    *reinterpret_cast<GByte*>(&bandBuffers[b][offset]) =
//                        static_cast<GByte>(min(max(val + 0.5, 0.0), 255.0));
//                }
//            }
//        }
//
//        // 写入输出图像
//        for (int b = 0; b < nBands; b++) {
//            poDstDS->GetRasterBand(b + 1)->RasterIO(
//                GF_Write,
//                0, y,
//                outputWidth, 1,
//                bandBuffers[b],
//                outputWidth, 1,
//                dataType,
//                0, 0
//            );
//        }
//    }
//    cout << endl;
//
//    // 9. 创建TFW文件（世界文件）
//    string tfwPath = outputPath;
//    size_t dotPos = tfwPath.find_last_of('.');
//    if (dotPos != string::npos) {
//        tfwPath.replace(dotPos + 1, string::npos, "tfw");
//    }
//    else {
//        tfwPath += ".tfw";
//    }
//
//    ofstream tfwFile(tfwPath);
//    if (tfwFile.is_open()) {
//        tfwFile << fixed << setprecision(10);
//
//        // TFW文件格式（6行）:
//        // 1. X方向像素大小
//        // 2. X方向旋转系数（通常0）
//        // 3. Y方向旋转系数（通常0）
//        // 4. Y方向像素大小（负值）
//        // 5. 左上角像素中心的X坐标
//        // 6. 左上角像素中心的Y坐标
//
//        tfwFile << targetGeoRes << endl;         // X方向地理分辨率
//        tfwFile << 0.0 << endl;                  // X方向旋转系数
//        tfwFile << 0.0 << endl;                  // Y方向旋转系数
//        tfwFile << -targetGeoRes << endl;         // Y方向地理分辨率（负值）
//
//        // 计算左上角像素中心坐标
//        double topLeftCenterX = dstTopLeftX + targetGeoRes / 2.0;
//        double topLeftCenterY = dstTopLeftY + targetGeoRes / 2.0; // 注意：Y方向是负值，所以加正值是向下移动
//
//        tfwFile << topLeftCenterX << endl;        // 左上角像素中心X坐标
//        tfwFile << topLeftCenterY << endl;        // 左上角像素中心Y坐标
//
//        tfwFile.close();
//        cout << "已生成TFW文件: " << tfwPath << endl;
//    }
//    else {
//        cerr << "警告：无法创建TFW文件: " << tfwPath << endl; 
//    }
//
//    // 10. 清理资源
//    for (int b = 0; b < nBands; b++) {
//        delete[] bandBuffers[b];
//    }
//
//    GDALClose(poSrcDS);
//    GDALClose(poDstDS);
//    GDALClose(poBaseDS);
//    CSLDestroy(papszOptions);
//
//    cout << "重采样图像已保存: " << outputPath << endl;
//    cout << "TFW文件已保存: " << tfwPath << endl;
//    cout << "输出尺寸: " << outputWidth << "x" << outputHeight << " 像素" << endl;
//    cout << "目标地理分辨率: " << targetGeoRes << " 单位/像素" << endl;
//}
//
//
//void ImageRegistration::geometricResampleKeepResolution(const string& inputPath, const string& outputPath) {
//    // 初始化GDAL
//    GDALAllRegister();
//
//    // 1. 打开输入图像
//    GDALDataset* poSrcDS = (GDALDataset*)GDALOpen(inputPath.c_str(), GA_ReadOnly);
//    if (!poSrcDS) {
//        cerr << "无法打开输入图像: " << inputPath << endl;
//        return;
//    }
//
//    // 获取输入图像信息
//    int srcWidth = poSrcDS->GetRasterXSize();
//    int srcHeight = poSrcDS->GetRasterYSize();
//    int nBands = poSrcDS->GetRasterCount();
//    GDALDataType dataType = poSrcDS->GetRasterBand(1)->GetRasterDataType();
//
//    // 获取原始像元大小（分辨率）
//    double adfSrcGeoTransform[6];
//    poSrcDS->GetGeoTransform(adfSrcGeoTransform);
//    double pixelSizeX = fabs(adfSrcGeoTransform[1]);  // X方向像元大小
//    double pixelSizeY = fabs(adfSrcGeoTransform[5]);  // Y方向像元大小
//
//    // 2. 计算变换后的图像范围
//    computeTransformedImageRange(srcWidth, srcHeight);
//
//    cout << "卫星影像变换后的范围: ["
//        << minX << ", " << maxX << "] x ["
//        << minY << ", " << maxY << "]" << endl;
//
//    // 3. 计算输出图像尺寸 - 使用原始像元大小
//    int outputWidth = static_cast<int>(ceil((maxX - minX) / pixelSizeX));
//    int outputHeight = static_cast<int>(ceil((maxY - minY) / pixelSizeY));
//
//    cout << "输出图像尺寸: " << outputWidth << " x " << outputHeight << endl;
//    cout << "X方向像元大小: " << pixelSizeX << " 单位" << endl;
//    cout << "Y方向像元大小: " << pixelSizeY << " 单位" << endl;
//    cout << "波段数量: " << nBands << endl;
//
//    // 4. 创建输出数据集
//    GDALDriver* poDriver = GetGDALDriverManager()->GetDriverByName("GTiff");
//    if (!poDriver) {
//        cerr << "GTiff驱动不可用" << endl;
//        GDALClose(poSrcDS);
//        return;
//    }
//
//    // 设置创建选项
//    char** papszOptions = NULL;
//    papszOptions = CSLSetNameValue(papszOptions, "COMPRESS", "LZW");
//    papszOptions = CSLSetNameValue(papszOptions, "PREDICTOR", "2");
//    papszOptions = CSLSetNameValue(papszOptions, "TILED", "YES");
//
//    GDALDataset* poDstDS = poDriver->Create(
//        outputPath.c_str(),
//        outputWidth,
//        outputHeight,
//        nBands,
//        dataType,
//        papszOptions
//    );
//
//    if (!poDstDS) {
//        cerr << "无法创建输出图像: " << outputPath << endl;
//        GDALClose(poSrcDS);
//        return;
//    }
//
//    // 5. 设置地理变换 - 使用原始像元大小
//    double adfDstGeoTransform[6] = {
//        minX,          // 左上角X坐标
//        pixelSizeX,    // X方向像元大小 (保留原始大小)
//        0,             // 旋转系数
//        maxY,          // 左上角Y坐标
//        0,             // 旋转系数
//        -pixelSizeY    // Y方向像元大小 (负值，保留原始大小)
//    };
//    poDstDS->SetGeoTransform(adfDstGeoTransform);
//
//    // 复制投影信息
//    const char* pszSrcProjection = poSrcDS->GetProjectionRef();
//    if (pszSrcProjection && strlen(pszSrcProjection) > 0) {
//        poDstDS->SetProjection(pszSrcProjection);
//    }
//
//    // 6. 处理每个输出像素
//    for (int y = 0; y < outputHeight; y++) {
//        // 显示进度
//        if (y % 10 == 0 || y == outputHeight - 1) {
//            cout << "处理中: " << (y + 1) << "/" << outputHeight << " 行 ("
//                << fixed << setprecision(1) << (100.0 * (y + 1) / outputHeight)
//                << "%)" << "\r" << flush;
//        }
//
//        for (int x = 0; x < outputWidth; x++) {
//            // 计算世界坐标（像素中心）
//            double worldX = minX + (x + 0.5) * pixelSizeX;
//            double worldY = maxY - (y + 0.5) * pixelSizeY;  // Y轴翻转
//
//            // 执行逆变换获取源图像坐标
//            auto [srcX, srcY] = polynomialSecondInverseTransform(worldX, worldY, 1e-5, 50);
//
//            // 处理每个波段
//            for (int b = 0; b < nBands; b++) {
//                GDALRasterBand* poBand = poSrcDS->GetRasterBand(b + 1);
//                double val = 0.0;
//
//                // 边界内进行插值
//                if (srcX >= 0 && srcY >= 0 && srcX < srcWidth && srcY < srcHeight) {
//                    // 双线性插值
//                    int x1 = static_cast<int>(srcX);
//                    int y1 = static_cast<int>(srcY);
//                    int x2 = min(x1 + 1, srcWidth - 1);
//                    int y2 = min(y1 + 1, srcHeight - 1);
//
//                    double dx = srcX - x1;
//                    double dy = srcY - y1;
//
//                    double v11, v12, v21, v22;
//                    poBand->RasterIO(GF_Read, x1, y1, 1, 1, &v11, 1, 1, GDT_Float64, 0, 0);
//                    poBand->RasterIO(GF_Read, x2, y1, 1, 1, &v12, 1, 1, GDT_Float64, 0, 0);
//                    poBand->RasterIO(GF_Read, x1, y2, 1, 1, &v21, 1, 1, GDT_Float64, 0, 0);
//                    poBand->RasterIO(GF_Read, x2, y2, 1, 1, &v22, 1, 1, GDT_Float64, 0, 0);
//
//                    val = (1 - dx) * (1 - dy) * v11 +
//                        dx * (1 - dy) * v12 +
//                        (1 - dx) * dy * v21 +
//                        dx * dy * v22;
//                }
//
//                // 写入输出像素
//                int offset = y * outputWidth + x;
//                poDstDS->GetRasterBand(b + 1)->RasterIO(
//                    GF_Write,
//                    x, y,
//                    1, 1,
//                    &val,
//                    1, 1,
//                    GDT_Float64,
//                    0, 0
//                );
//            }
//        }
//    }
//    cout << endl;
//
//    // 7. 清理资源
//    GDALClose(poSrcDS);
//    GDALClose(poDstDS);
//    CSLDestroy(papszOptions);
//
//    cout << "重采样图像已保存: " << outputPath << endl;
//    cout << "输出尺寸: " << outputWidth << "x" << outputHeight << " 像素" << endl;
//    cout << "保持原始像元大小: X=" << pixelSizeX << ", Y=" << pixelSizeY << endl;
//}
//
//
//
//
//
//
//
//
//void ImageRegistration::geometricResampleGDALtfw(const string& inputPath,
//    const string& outputPath,
//    double pixelSizeFactor,
//    const string& baseMapPath)
//{
//    // 初始化GDAL
//    GDALAllRegister();
//
//    // 1. 打开底图（参考图像）获取地理信息
//    GDALDataset* poBaseDS = (GDALDataset*)GDALOpen(baseMapPath.c_str(), GA_ReadOnly);
//    if (!poBaseDS) {
//        cerr << "无法打开底图图像: " << baseMapPath << endl;
//        return;
//    }
//
//    // 获取底图的地理变换参数
//    double baseGeoTransform[6];
//    if (poBaseDS->GetGeoTransform(baseGeoTransform) != CE_None) {
//        cerr << "底图缺少地理变换信息" << endl;
//        GDALClose(poBaseDS);
//        return;
//    }
//
//    // 获取底图的分辨率
//    double baseResX = fabs(baseGeoTransform[1]);
//    double baseResY = fabs(baseGeoTransform[5]);
//
//    // 2. 打开输入图像
//    GDALDataset* poSrcDS = (GDALDataset*)GDALOpen(inputPath.c_str(), GA_ReadOnly);
//    if (!poSrcDS) {
//        cerr << "无法打开输入图像: " << inputPath << endl;
//        GDALClose(poBaseDS);
//        return;
//    }
//
//    // 获取输入图像信息
//    int srcWidth = poSrcDS->GetRasterXSize();
//    int srcHeight = poSrcDS->GetRasterYSize();
//    int nBands = poSrcDS->GetRasterCount();
//    GDALDataType dataType = poSrcDS->GetRasterBand(1)->GetRasterDataType();
//    int dataTypeSize = GDALGetDataTypeSize(dataType) / 8;
//
//    // 3. 计算变换后的图像范围
//    computeTransformedImageRange(srcWidth, srcHeight);
//
//    cout << "卫星影像变换后的像素范围: ["
//        << minX << ", " << maxX << "] x ["
//        << minY << ", " << maxY << "]" << endl;
//
//    // 4. 计算目标地理分辨率（根据底图分辨率和缩放因子）
//    double targetRes = baseResX * pixelSizeFactor;
//
//    // 5. 计算配准后的实际地理范围（关键修正）
//    // 将变换后的像素坐标转换为地理坐标
//    double geoMinX = baseGeoTransform[0] + minX * baseGeoTransform[1] + minY * baseGeoTransform[2];
//    double geoMaxX = baseGeoTransform[0] + maxX * baseGeoTransform[1] + maxY * baseGeoTransform[2];
//    double geoMinY = baseGeoTransform[3] + minX * baseGeoTransform[4] + minY * baseGeoTransform[5];
//    double geoMaxY = baseGeoTransform[3] + maxX * baseGeoTransform[4] + maxY * baseGeoTransform[5];
//
//    cout << "卫星影像变换后的地理范围: ["
//        << geoMinX << ", " << geoMaxX << "] x ["
//        << geoMinY << ", " << geoMaxY << "]" << endl;
//
//    // 6. 计算输出图像尺寸
//    int outputWidth = static_cast<int>(ceil((geoMaxX - geoMinX) / targetRes));
//    int outputHeight = static_cast<int>(ceil((geoMaxY - geoMinY) / targetRes));
//
//    cout << "输出图像尺寸: " << outputWidth << " x " << outputHeight << " 像素" << endl;
//    cout << "目标地理分辨率: " << targetRes << " 单位/像素" << endl;
//    cout << "波段数量: " << nBands << endl;
//
//    // 7. 创建输出数据集
//    GDALDriver* poDriver = GetGDALDriverManager()->GetDriverByName("GTiff");
//    if (!poDriver) {
//        cerr << "GTiff驱动不可用" << endl;
//        GDALClose(poSrcDS);
//        GDALClose(poBaseDS);
//        return;
//    }
//
//    char** papszOptions = NULL;
//    papszOptions = CSLSetNameValue(papszOptions, "COMPRESS", "LZW");
//    papszOptions = CSLSetNameValue(papszOptions, "PREDICTOR", "2");
//    papszOptions = CSLSetNameValue(papszOptions, "TILED", "YES");
//
//    GDALDataset* poDstDS = poDriver->Create(
//        outputPath.c_str(),
//        outputWidth,
//        outputHeight,
//        nBands,
//        dataType,
//        papszOptions
//    );
//
//    if (!poDstDS) {
//        cerr << "无法创建输出图像: " << outputPath << endl;
//        GDALClose(poSrcDS);
//        GDALClose(poBaseDS);
//        return;
//    }
//
//    // 8. 计算并设置地理变换参数
//    double dstTopLeftX = geoMinX;
//    double dstTopLeftY = geoMaxY; // 注意：Y最大为上边界
//
//    double dstGeoTransform[6] = {
//        dstTopLeftX,     // 左上角X坐标
//        targetRes,       // X方向分辨率
//        0,               // X旋转
//        dstTopLeftY,     // 左上角Y坐标（上边界）
//        0,               // Y旋转
//        -targetRes       // Y方向分辨率（负值，表示Y向下减小）
//    };
//    poDstDS->SetGeoTransform(dstGeoTransform);
//
//    // 设置投影
//    const char* baseProjection = poBaseDS->GetProjectionRef();
//    if (baseProjection && strlen(baseProjection) > 0) {
//        poDstDS->SetProjection(baseProjection);
//    }
//
//    // 9. 为每个波段分配缓冲区
//    vector<GByte*> bandBuffers(nBands);
//    for (int b = 0; b < nBands; ++b) {
//        bandBuffers[b] = new GByte[outputWidth * dataTypeSize];
//    }
//
//    // 10. 处理每个输出像素
//    for (int y = 0; y < outputHeight; y++) {
//        // 显示进度
//        if (y % 100 == 0 || y == outputHeight - 1) {
//            cout << "处理中: " << (y + 1) << "/" << outputHeight << " 行 ("
//                << fixed << setprecision(1) << (100.0 * (y + 1) / outputHeight)
//                << "%)" << "\r" << flush;
//        }
//
//        for (int x = 0; x < outputWidth; x++) {
//            // 计算当前输出像素的地理坐标（像素中心）
//            double geoX = geoMinX + (x + 0.5) * targetRes;
//            double geoY = geoMaxY - (y + 0.5) * targetRes; // Y轴向下减小
//
//            // 计算当前地理坐标对应的底图像素坐标
//            double det = baseGeoTransform[1] * baseGeoTransform[5] - baseGeoTransform[2] * baseGeoTransform[4];
//
//            double baseX = (baseGeoTransform[5] * (geoX - baseGeoTransform[0]) -
//                baseGeoTransform[2] * (geoY - baseGeoTransform[3])) / det;
//
//            double baseY = (-baseGeoTransform[4] * (geoX - baseGeoTransform[0]) +
//                baseGeoTransform[1] * (geoY - baseGeoTransform[3])) / det;
//
//            // 执行逆变换：底图像素坐标 -> 原始图像素坐标
//            auto [srcX, srcY] = polynomialSecondInverseTransform(baseX, baseY, 1e-5, 50);
//
//            // 处理每个波段
//            for (int b = 0; b < nBands; b++) {
//                GDALRasterBand* poBand = poSrcDS->GetRasterBand(b + 1);
//                double val = 0.0;
//
//                // 边界检查
//                if (srcX >= 0 && srcY >= 0 && srcX < srcWidth && srcY < srcHeight) {
//                    // 双线性插值
//                    int x1 = static_cast<int>(srcX);
//                    int y1 = static_cast<int>(srcY);
//                    int x2 = min(x1 + 1, srcWidth - 1);
//                    int y2 = min(y1 + 1, srcHeight - 1);
//
//                    double dx = srcX - x1;
//                    double dy = srcY - y1;
//
//                    double v11, v12, v21, v22;
//                    poBand->RasterIO(GF_Read, x1, y1, 1, 1, &v11, 1, 1, GDT_Float64, 0, 0);
//                    poBand->RasterIO(GF_Read, x2, y1, 1, 1, &v12, 1, 1, GDT_Float64, 0, 0);
//                    poBand->RasterIO(GF_Read, x1, y2, 1, 1, &v21, 1, 1, GDT_Float64, 0, 0);
//                    poBand->RasterIO(GF_Read, x2, y2, 1, 1, &v22, 1, 1, GDT_Float64, 0, 0);
//
//                    val = (1 - dx) * (1 - dy) * v11 +
//                        dx * (1 - dy) * v12 +
//                        (1 - dx) * dy * v21 +
//                        dx * dy * v22;
//                }
//
//                // 计算缓冲区偏移
//                int offset = x * dataTypeSize;
//
//                // 根据数据类型写入
//                switch (dataType) {
//                case GDT_Byte:
//                    *reinterpret_cast<GByte*>(&bandBuffers[b][offset]) =
//                        static_cast<GByte>(min(max(val + 0.5, 0.0), 255.0));
//                    break;
//                case GDT_UInt16:
//                    *reinterpret_cast<GUInt16*>(&bandBuffers[b][offset]) =
//                        static_cast<GUInt16>(min(max(val + 0.5, 0.0), 65535.0));
//                    break;
//                case GDT_Int16:
//                    *reinterpret_cast<GInt16*>(&bandBuffers[b][offset]) =
//                        static_cast<GInt16>(min(max(val + 0.5, -32768.0), 32767.0));
//                    break;
//                case GDT_Float32:
//                    *reinterpret_cast<float*>(&bandBuffers[b][offset]) = static_cast<float>(val);
//                    break;
//                case GDT_Float64:
//                    *reinterpret_cast<double*>(&bandBuffers[b][offset]) = val;
//                    break;
//                default:
//                    *reinterpret_cast<GByte*>(&bandBuffers[b][offset]) =
//                        static_cast<GByte>(min(max(val + 0.5, 0.0), 255.0));
//                }
//            }
//        }
//
//        // 写入输出图像
//        for (int b = 0; b < nBands; b++) {
//            poDstDS->GetRasterBand(b + 1)->RasterIO(
//                GF_Write,
//                0, y,
//                outputWidth, 1,
//                bandBuffers[b],
//                outputWidth, 1,
//                dataType,
//                0, 0
//            );
//        }
//    }
//    cout << endl;
//
//    // 11. 创建TFW文件
//    string tfwPath = outputPath;
//    size_t dotPos = tfwPath.find_last_of('.');
//    if (dotPos != string::npos) {
//        tfwPath.replace(dotPos + 1, string::npos, "tfw");
//    }
//    else {
//        tfwPath += ".tfw";
//    }
//
//    ofstream tfwFile(tfwPath);
//    if (tfwFile.is_open()) {
//        tfwFile << fixed << setprecision(10);
//
//        // TFW文件格式:
//        tfwFile << targetRes << endl;         // X方向分辨率
//        tfwFile << 0.0 << endl;              // X方向旋转
//        tfwFile << 0.0 << endl;              // Y方向旋转
//        tfwFile << -targetRes << endl;        // Y方向分辨率（负值）
//
//        // 左上角像素中心坐标
//        double topLeftCenterX = dstTopLeftX + targetRes / 2.0;
//        double topLeftCenterY = dstTopLeftY + (-targetRes) / 2.0;
//
//        tfwFile << topLeftCenterX << endl;
//        tfwFile << topLeftCenterY << endl;
//
//        tfwFile.close();
//        cout << "已生成TFW文件: " << tfwPath << endl;
//    }
//    else {
//        cerr << "警告：无法创建TFW文件: " << tfwPath << endl;
//    }
//
//    // 12. 清理资源
//    for (int b = 0; b < nBands; b++) {
//        delete[] bandBuffers[b];
//    }
//
//    GDALClose(poSrcDS);
//    GDALClose(poDstDS);
//    GDALClose(poBaseDS);
//    CSLDestroy(papszOptions);
//
//    cout << "重采样完成!" << endl;
//    cout << "输出图像: " << outputPath << endl;
//    cout << "TFW文件: " << tfwPath << endl;
//    cout << "尺寸: " << outputWidth << "x" << outputHeight << " 像素" << endl;
//    cout << "分辨率: " << targetRes << " 单位/像素" << endl;
//}