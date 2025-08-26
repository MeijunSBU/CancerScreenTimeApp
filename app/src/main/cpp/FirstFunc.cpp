#include "FirstFunc.h"
#include <cmath>
#include <iostream>
#include <fstream>
#include <vector>
#include <cstring>

int CancerSite = 0;
int CancerRisk = 1;
int Gender = 0;
double CurrentAge = 40.0;
double preselect_p = 0.1;

static int Ns = 20;
static double LifeTable[120][7];
static double ft[120];

void f_T(double current_age)
{
    int i, j;
    int Age_t0 = (int)current_age;
    double an[120], bn[120];

    for (i = 0; i < 120; i++) {
        ft[i] = 0.;
        if (Gender == 0)
            bn[i] = LifeTable[i][1];
        else
            bn[i] = LifeTable[i][4];
        an[i] = 1 - bn[i];
    }

    ft[Age_t0] = 1 - an[Age_t0];
    for (j = 1; j < (120 - Age_t0); j++) {
        ft[Age_t0 + j] = 1 - an[Age_t0 + j];
        for (i = 1; i < (j + 1); i++)
            ft[Age_t0 + j] *= an[Age_t0 + i - 1];
    }
}

cal_PDF::cal_PDF() {}

cal_PDF::cal_PDF(double a0_)
{
    a0 = a0_;
}

void cal_PDF::init(const char* life_table_path)
{
    b[0] = 0.9;
    b[1] = 0.;

    if (CancerSite != 1) {
        wMax = 0.2;
        w[0] = 4.344;
        w[1] = 0.164;
    }
    if (CancerSite == 1 && Gender == 0) {
        wMax = 0.3;
        w[0] = 4.253;
        w[1] = 0.017;
    }
    if (CancerSite == 1 && Gender == 1) {
        wMax = 0.3;
        w[0] = 4.253;
        w[1] = 0.021;
    }

    switch (CancerRisk) {
        case 5:
            lambda[0] = 0.7415355;
            lambda[1] = 2.5;
            break;
        case 4:
            lambda[0] = 0.1310862;
            lambda[1] = 2.5;
            break;
        case 3:
            lambda[0] = 0.04756952;
            lambda[1] = 2.5;
            break;
        case 2:
            lambda[0] = 0.01326499;
            lambda[1] = 2.5;
            break;
        default:
            if (CancerSite == 0) {
                lambda[0] = 0.478;
                lambda[1] = 1.395;
            }
            if (CancerSite == 1 && Gender == 0) {
                lambda[0] = 0.305;
                lambda[1] = 2.614;
            }
            if (CancerSite == 1 && Gender == 1) {
                lambda[0] = 0.190;
                lambda[1] = 3.512;
            }
    }

    std::ifstream in_file(life_table_path);
    for (size_t i = 0; i < 120; ++i) {
        for (size_t j = 0; j < 7; ++j) {
            in_file >> LifeTable[i][j];
        }
    }
    in_file.close();
}

void cal_PDF::print_Results()
{
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "inside scr, max value of w is " << wMax << std::endl;
    std::cout << "E(L|D=1) = " << EL << std::endl;
    std::cout << "E(L^2|D=1) = " << EL2 << std::endl;
    std::cout << "var(L|D=1) = " << EL2 - EL * EL << std::endl;
    double sd = sqrt(EL2 - EL * EL);
    std::cout << "standard deviation of (L|D=1) = " << sd << std::endl;
}

std::vector<double> cal_PDF::getX_lead()
{
    return x_lead;
}

std::vector<double> cal_PDF::getY_lead()
{
    return y_lead;
}

double cal_PDF::beta(double x)
{
    return b[0];
}

double cal_PDF::wx(double x)
{
    if (x == 0.0)
        return 0.0;
    else
        return wMax * exp(-(log(x) - w[0]) * (log(x) - w[0]) / (2.0 * w[1])) / x / sqrt(2 * M_PI * w[1]);
}

double cal_PDF::Q(double x)
{
    double lam = lambda[0];
    double alpha = lambda[1];

    if (x <= 0)
        return 1.0;
    else
        return exp(-lam * pow(x, alpha));
}

double cal_PDF::q(double x)
{
    double lam = lambda[0];
    double alpha = lambda[1];

    if (x <= 0)
        return 0.0;
    else
        return alpha * lam * pow(x, alpha - 1) * Q(x);
}

double cal_PDF::Int_w(int n, double a, double b)
{
    int i;
    double x_i;
    double delta_x = (b - a) / n;
    double In = wx(a) + wx(b);

    for (i = 1; i < n; i++) {
        x_i = a + i * delta_x;
        In += 2.0 * wx(x_i);
    }
    return (In * delta_x / 2.0);
}

double cal_PDF::Int_wq(int n, double a, double b, double t)
{
    int i;
    double x_i;
    double delta_x = (b - a) / n;
    double In = wx(a) * q(t - a) + wx(b) * q(t - b);

    for (i = 1; i < n; i++) {
        x_i = a + i * delta_x;
        In += 2.0 * wx(x_i) * q(t - x_i);
    }
    return (In * delta_x / 2.0);
}

double cal_PDF::Int_wQ(int n, double a, double b, double t)
{
    int i;
    double x_i;
    double delta_x = (b - a) / n;
    double In = wx(a) * Q(t - a) + wx(b) * Q(t - b);

    if (a >= b || n <= 0)
        return 0.0;

    for (i = 1; i < n; i++) {
        x_i = a + i * delta_x;
        In += 2.0 * wx(x_i) * Q(t - x_i);
    }
    return (In * delta_x / 2.0);
}

double cal_PDF::Int_w1Q(int n, double a, double b)
{
    int i;
    double x_i;
    double delta_x = (b - a) / n;
    double In = wx(a) * (1 - Q(b - a));

    if (a >= b || n <= 0)
        return 0.0;

    for (i = 1; i < n; i++) {
        x_i = a + i * delta_x;
        In += 2.0 * wx(x_i) * (1.0 - Q(b - x_i));
    }
    return (In * delta_x / 2.0);
}

double cal_PDF::Int_wQ_Q(int n, double a, double b, double t1, double t2)
{
    int i;
    double x_i;
    double delta_x = (b - a) / n;
    double In = wx(a) * (Q(t1 - a) - Q(t2 - a));

    if (a >= b || n <= 0)
        return 0.0;

    In += wx(b) * (Q(t1 - b) - Q(t2 - b));

    for (i = 1; i < n; i++) {
        x_i = a + i * delta_x;
        In += 2.0 * wx(x_i) * (Q(t1 - x_i) - Q(t2 - x_i));
    }
    return (In * delta_x / 2.0);
}

double cal_PDF::P_I0()
{
    int n1 = (int)(Ns * a0);
    int n2 = (int)(Ns * (t0 - a0));
    double P = Int_wQ_Q(n1, 0., a0, a0, t0);

    P += Int_w1Q(n2, a0, t0);
    return P;
}

double cal_PDF::P_D0()
{
    int Nlong = (int)(Ns * t0);
    double P = beta(t0) * Int_wQ(Nlong, 0., t0, t0);
    return P;
}

double cal_PDF::f_Lz(double z)
{
    double fL = 0.0;
    int Nlong = (int)(t0 * Ns);
    fL = Int_wq(Nlong, 0., t0, (t0 + z));
    fL *= beta(t0);
    return fL;
}

void cal_PDF::optimalFirst()
{
    double a, b;
    double epsilon = 0.00001, f1;
    double I0, D0;
    double target_percent = preselect_p;

    a = CurrentAge;
    b = 119;
    t0 = (a + b) / 2;
    I0 = P_I0();
    D0 = P_D0();
    f1 = I0 / (I0 + D0);

    while (fabs(f1 - target_percent) > epsilon && fabs(b - a) > epsilon) {
        if (f1 > target_percent)
            b = t0;
        else
            a = t0;

        t0 = (a + b) / 2;
        I0 = P_I0();
        D0 = P_D0();
        f1 = I0 / (I0 + D0);
    }
    t_opt = t0;
}

void cal_PDF::leadtime()
{
    int i;
    int n_z = 1000;
    double delta_z = 0.01;
    double z_i;
    double sum1 = 1, sum2 = 1;
    double med = 0.;
    double upper95CI = 0.;
    double CDF = 0.;
    double maxL = 0.;
    double mode_L = 0.;

    D0 = P_D0();

    x_lead.clear();
    y_lead.clear();
    x_lead.push_back(0.001);
    y_lead.push_back(f_Lz(0.001) / D0);

    EL = 0.;
    EL2 = 0.;
    for (i = 1; i <= n_z; i++) {
        z_i = i * delta_z;
        x_lead.push_back(z_i);
        y_lead.push_back(f_Lz(z_i) / D0);

        if (y_lead[i] >= y_lead[i - 1]) {
            mode_L = z_i;
            maxL = y_lead[i];
        }
        CDF += (y_lead[i - 1] + y_lead[i]) * delta_z / 2.0;
        if (fabs(sum1) > fabs(CDF - 0.5)) {
            med = x_lead[i];
        }
        if (fabs(sum2) > fabs(CDF - 0.95)) {
            upper95CI = x_lead[i];
        }
        sum1 = CDF - 0.5;
        sum2 = CDF - 0.95;

        EL += delta_z * y_lead[i] * z_i;
        EL2 += delta_z * y_lead[i] * z_i * z_i;
    }
    Median_lead = med;
    maxLeadTimeGain = mode_L;
}

double cal_PDF::Pr_Dis1(double T)
{
    double Prob = Int_wQ_Q((int)(Ns * t0), 0., t0, t0, T);
    Prob += Int_w1Q((int)(Ns * (T - t0)), t0, T);
    return Prob;
}

void cal_PDF::P_risk()
{
    int i;
    double p_risk = 0.0;
    double ftt, x_i;
    double t0 = CurrentAge;
    double lb = CurrentAge;
    double ub = 119.0;
    double delta_x = 0.1;
    int n = (int)((ub - lb) / delta_x);

    for (i = 0; i < 120; i++)
        ft[i] = 0;
    f_T((int)(t0));

    for (i = 1; i < n; i++) {
        x_i = lb + i * delta_x;
        ftt = ft[(int)x_i];
        p_risk += Pr_Dis1(x_i) * ftt;
    }
    p_risk *= delta_x;
    this->p_liferisk = p_risk;
}

double cal_PDF::OverD(double T)
{
    return beta(t0) * Int_wQ((int)(t0 * Ns), 0, t0, T);
}

void cal_PDF::Prob_OverD()
{
    double t0 = this->t_opt;
    double p_OverD;
    double lb = t0;
    double ub = 119.0;
    int i;
    double x_i;
    double ftt;
    double delta_x = 0.01;
    int n = (int)((ub - lb) / delta_x);
    double Pr_D0 = P_D0();
    double error;

    for (i = 0; i < 120; i++)
        ft[i] = 0;
    f_T((int)(t0));

    ftt = ft[(int)lb];
    p_OverD = OverD(lb) * ftt;

    ftt = ft[(int)ub];
    p_OverD += OverD(ub) * ftt;

    for (i = 1; i < n; i++) {
        x_i = lb + i * delta_x;
        ftt = ft[(int)x_i];
        p_OverD += 2 * OverD(x_i) * ftt;
    }
    p_OverD *= delta_x / 2.0 / Pr_D0;
    error = (t0 - (int)t0) * ft[(int)t0];
    this->Prob_Overdiag = p_OverD / (1 - error);
}