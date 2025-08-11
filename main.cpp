// Ö÷º¯Êý
#include"ImageRegistration.h"
#include"CFile.h"



int main() {
 
    //const char* file1 = "txt\\gcps_PANToDOM.txt";
    const char* file1 = "txt\\gcp_cs.txt";
    const char* file2 = "txt\\checkpoints_PANToDOM.txt";
    const char* file3 = "txt\\gcps_MultiToDOM.txt";
    string inputpath = "MSA2.tif";
    //string inputpath = "PAN2.tif";
    string basepath = "D:\\Data_RS\\ref\\ref.tif";
    string outputpath = "result\\result_MSA_Homo.tif";

    CFile fl;
    vector<GCP> gcps = fl.loadData(file1);  
    vector<GCP> checkPoints= fl.loadData(file2);
    vector<GCP> ps = fl.loadData(file3);

    //cout << "¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¶þ½×¶àÏîÊ½¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª" << endl;
    //ImageRegistration reg(gcps,2);
    //reg.polynomialSecond();
    //reg.computeRMSE(gcps, "È«É«Ó°Ïñ-¶þ½×¶àÏîÊ½", 2);
    //reg.resPolySec(inputpath, basepath, outputpath);

    cout << "¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª·ÂÉä±ä»»¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª" << endl;
    ImageRegistration reg(gcps, 1);
    reg.computeAffine();
    reg.computeRMSE(gcps, "·ÂÉä±ä»»", 1);
    //reg.resamplePoly(inputpath, basepath, outputpath, 1);

    //cout << "¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ªµ¥Ó¦ÐÔ¾ØÕó¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª¡ª" << endl;
    //ImageRegistration reg(gcps, 3);
    //vector<double> H = reg.solveHomography(gcps);
    //reg.printHomoRMSE(gcps, H);
    ////reg.resampleHomo(inputpath, basepath, outputpath, H);



    system("pause");
    return 0;
}