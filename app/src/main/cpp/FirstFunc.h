#pragma once
#include <vector>
#define PI 3.14159265358979323846

void f_T(double current_age);

class cal_PDF {
public:
    cal_PDF();
    cal_PDF(double a0_);
    void init(const char* life_table_path);
    void optimalFirst();
    void leadtime();
    void P_risk();
    void Prob_OverD();
    void print_Results();
    std::vector<double> getX_lead();
    std::vector<double> getY_lead();

    // Results for JNI
    double t_opt = 0.0;
    double Prob_Overdiag = 0.0;
    double Median_lead = 0.0;
    double maxLeadTimeGain = 0.0;
    double p_liferisk = 0.0;

private:
    double wMax;
    double w[2];
    double lambda[2];
    double b[2];
    double a0;
    double t0;
    double T;
    double EL;
    double EL2;
    double D0;
    std::vector<double> x_lead, y_lead;

    double beta(double x);
    double wx(double x);
    double Q(double x);
    double q(double x);
    double Int_w(int n, double a, double b);
    double Int_wQ(int n, double a, double b, double t);
    double Int_wq(int n, double a, double b, double t);
    double Int_w1Q(int n, double a, double b);
    double Int_wQ_Q(int n, double a, double b, double t1, double t2);
    double P_I0();
    double P_D0();
    double f_Lz(double z);
    double OverD(double T);
    double Pr_Dis1(double T);
};