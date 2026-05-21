// iir_filter.h
#pragma once

class ButterworthLPF {
public:
    float fs, fc;
    int   n_ch;

    float *x1, *x2, *y1, *y2;
    float b0, b1, b2, a1, a2;

    ButterworthLPF(float fs = 500.0f, float fc = 8.0f, int n_channels = 6)
        : fs(fs), fc(fc), n_ch(n_channels) {

        x1 = new float[n_ch]();
        x2 = new float[n_ch]();
        y1 = new float[n_ch]();
        y2 = new float[n_ch]();
        computeCoeffs();
    }

    ~ButterworthLPF() {
        delete[] x1; delete[] x2;
        delete[] y1; delete[] y2;
    }

    void computeCoeffs() {
        float w0     = 2.0f * M_PI * fc / fs;
        float cos_w0 = cosf(w0);
        float sin_w0 = sinf(w0);
        float Q      = 1.0f / sqrtf(2.0f);   // Butterworth
        float alpha  = sin_w0 / (2.0f * Q);

        float B0 = (1.0f - cos_w0) / 2.0f;
        float B1 =  1.0f - cos_w0;
        float B2 = (1.0f - cos_w0) / 2.0f;
        float A0 =  1.0f + alpha;
        float A1 = -2.0f * cos_w0;
        float A2 =  1.0f - alpha;

        b0 = B0 / A0;  b1 = B1 / A0;  b2 = B2 / A0;
        a1 = A1 / A0;  a2 = A2 / A0;
    }

    // Filtra un arreglo de n_ch valores, devuelve resultado en out[]
    void update(const float* in, float* out) {
        for (int i = 0; i < n_ch; i++) {
            float x = in[i];
            float y = b0*x + b1*x1[i] + b2*x2[i]
                           - a1*y1[i] - a2*y2[i];
            x2[i] = x1[i];  x1[i] = x;
            y2[i] = y1[i];  y1[i] = y;
            out[i] = y;
        }
    }

    void reset() {
        for (int i = 0; i < n_ch; i++)
            x1[i]=x2[i]=y1[i]=y2[i]=0.0f;
    }
};