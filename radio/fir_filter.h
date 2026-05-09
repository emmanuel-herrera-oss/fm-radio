#ifndef FIR_FILTER_H
#define FIR_FILTER_H

#include <span>
#include <vector>

class FirFilter {
public:
    FirFilter(std::span<const float> coefficients, size_t block_length, int decimation_factor = 1);
    void apply_cplx();
    void apply_real();
    std::span<const float> out_real();
    std::span<const float> out_imag();
    std::span<float> in_real();
    std::span<float> in_imag();


    std::vector<float> m_in_real;
    std::vector<float> m_in_imag;
    std::vector<float> m_out_real;
    std::vector<float> m_out_imag;
    std::vector<float> m_tail_real;
    std::vector<float> m_tail_imag;

    const std::vector<float> h;
    const size_t m_block_length;
    const size_t m_filter_length;
    const size_t output_length = m_block_length + m_filter_length - 1;
    const size_t m_decimation_factor;
};

#endif // FIR_FILTER_H
