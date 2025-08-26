#include <jni.h>
#include "FirstFunc.h"

extern int CancerSite, CancerRisk, Gender;
extern double CurrentAge, preselect_p;

static cal_PDF* g_pdf = nullptr;

extern "C"
JNIEXPORT jdoubleArray JNICALL
Java_com_example_andriodapp_MainActivity_calculateScreeningNative(
        JNIEnv* env,
        jobject,
        jint cancerSite,
        jint cancerRisk,
        jint gender,
        jdouble currentAge,
        jdouble incidenceProbability,
        jstring lifeTablePath) {

    CancerSite = cancerSite;
    CancerRisk = cancerRisk;
    Gender = gender;
    CurrentAge = currentAge;
    preselect_p = incidenceProbability;

    const char* path = env->GetStringUTFChars(lifeTablePath, nullptr);

    if (g_pdf) delete g_pdf;
    g_pdf = new cal_PDF(CurrentAge);
    g_pdf->init(path);
    g_pdf->optimalFirst();
    g_pdf->leadtime();
    g_pdf->P_risk();
    g_pdf->Prob_OverD();

    env->ReleaseStringUTFChars(lifeTablePath, path);

    jdoubleArray result = env->NewDoubleArray(5);
    jdouble fill[5];
    fill[0] = g_pdf->t_opt;
    fill[1] = g_pdf->Prob_Overdiag;
    fill[2] = g_pdf->Median_lead;
    fill[3] = g_pdf->maxLeadTimeGain;
    fill[4] = g_pdf->p_liferisk;
    env->SetDoubleArrayRegion(result, 0, 5, fill);
    return result;
}

extern "C"
JNIEXPORT jdoubleArray JNICALL
Java_com_example_andriodapp_MainActivity_getLeadTimeX(JNIEnv* env, jobject) {
    if (!g_pdf) return env->NewDoubleArray(0);
    auto x = g_pdf->getX_lead();
    jdoubleArray arr = env->NewDoubleArray(x.size());
    env->SetDoubleArrayRegion(arr, 0, x.size(), x.data());
    return arr;
}

extern "C"
JNIEXPORT jdoubleArray JNICALL
Java_com_example_andriodapp_MainActivity_getLeadTimeY(JNIEnv* env, jobject) {
    if (!g_pdf) return env->NewDoubleArray(0);
    auto y = g_pdf->getY_lead();
    jdoubleArray arr = env->NewDoubleArray(y.size());
    env->SetDoubleArrayRegion(arr, 0, y.size(), y.data());
    return arr;
}