#include "fir_filter.h"

FirFilter::FirFilter(std::span<const float> coefficients, size_t block_length, int decimation_factor):
    h(std::vector(coefficients.begin(), coefficients.end())),
    m_block_length(block_length),
    m_filter_length(coefficients.size()),
    m_decimation_factor(decimation_factor)
{
    m_in_real.resize(m_block_length);
    m_in_imag.resize(m_block_length);
    m_out_real.resize(m_block_length / m_decimation_factor);
    m_out_imag.resize(m_block_length / m_decimation_factor);
    m_tail_real.resize(m_filter_length - 1);
    m_tail_imag.resize(m_filter_length - 1);
}
std::span<float> FirFilter::in_real()
{
    return m_in_real;
}
std::span<float> FirFilter::in_imag()
{
    return m_in_imag;
}
std::span<const float> FirFilter::out_real()
{
    return m_out_real;
}
std::span<const float> FirFilter::out_imag()
{
    return m_out_imag;
}
void FirFilter::apply_cplx()
{
    for(int n = 0;n < output_length;n += m_decimation_factor){
        int h_idx = 0, x_idx = n;
        float acc_real = 0, acc_imag = 0;
        while(x_idx >= 0 && h_idx < m_filter_length){
            if(x_idx < m_block_length){
                acc_real += m_in_real[x_idx] * h[h_idx];
                acc_imag += m_in_imag[x_idx] * h[h_idx];
            }
            x_idx--;
            h_idx++;
        }
        if(n < m_filter_length - 1) {
            m_out_real[n / m_decimation_factor] = acc_real + m_tail_real[n];
            m_out_imag[n / m_decimation_factor] = acc_imag + m_tail_imag[n];
        }
        else if(n < m_block_length) {
            m_out_real[n / m_decimation_factor] = acc_real;
            m_out_imag[n / m_decimation_factor] = acc_imag;
        }
        else {
            m_tail_real[n - m_block_length] = acc_real;
            m_tail_imag[n - m_block_length] = acc_imag;
        }
    }
}

void FirFilter::apply_real() {
    for(int n = 0;n < output_length;n += m_decimation_factor){
        int h_idx = 0, x_idx = n;
        float acc = 0;
        while(x_idx >= 0 && h_idx < m_filter_length){
            if(x_idx < m_block_length){
                acc += m_in_real[x_idx] * h[h_idx];
            }
            x_idx--;
            h_idx++;
        }
        if(n < m_filter_length - 1) {
            m_out_real[n / m_decimation_factor] = acc + m_tail_real[n];
        }
        else if(n < m_block_length) {
            m_out_real[n / m_decimation_factor] = acc;
        }
        else {
            m_tail_real[n - m_block_length] = acc;
        }
    }
}

