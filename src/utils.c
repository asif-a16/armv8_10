// Inclusive
int select_bits(int input, char start, char end, int dont_care_mask) {
    unsigned int mask = ((1U << (end - start + 1)) - 1) << start;
    mask &= ~dont_care_mask;
    return (input & mask) >> start;
}