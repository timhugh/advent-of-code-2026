#include <arm_neon.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

constexpr uint16_t max_value = 1024;
constexpr uint16_t num_results = 3;

int main(int argc, char **argv) {
  /*
   * Step 1: open the input file
   */
  if (argc != 2) {
    fprintf(stderr, "first argument must be a path to an ids file\n");
    return 1;
  }

  FILE *file = fopen(argv[1], "r");
  if (!file) {
    perror("fopen");
    return 1;
  }

  /*
   * Step 2: iterate through each line in the file and increment the count of
   * that ID in a sparse set keyed by ID
   */
  uint16_t *sparse_counts = calloc(max_value, sizeof(*sparse_counts));
  if (!sparse_counts) {
    perror("calloc");
    fclose(file);
    return 1;
  }

  char buf[6];
  while (fgets(buf, sizeof(buf), file)) {
    uint16_t val = strtol(buf, NULL, 10);
    sparse_counts[val]++;
  }
  fclose(file);

  /*
   * Step 3: Iterate through the counts and find the <num_results> highest and
   * lowest occurring IDs.
   *
   * I wanted to try a SIMD approach, so this next part produces <num_results> *
   * 8 candidates each for highest and lowest that we'll clean up with a quick
   * scalar loop later.
   */

  // Vector storage for the results
  uint16x8_t top_counts[num_results];
  uint16x8_t top_indices[num_results];
  uint16x8_t bottom_counts[num_results];
  uint16x8_t bottom_indices[num_results];
  for (size_t i = 0; i < num_results; i++) {
    top_counts[i] = vdupq_n_u16(0);
    top_indices[i] = vdupq_n_u16(0);
    bottom_counts[i] = vdupq_n_u16(UINT16_MAX);
    bottom_indices[i] = vdupq_n_u16(UINT16_MAX);
  }

  /*
   * For each group of 8 counts, we'll load the counts and indices into vectors,
   * then iterate over the <num_results> result vectors. For each tier, we
   * create a greater-than mask and a lesser-than mask, then use the masks to
   * assign the min/max back to the top/bottom results and carry the max/min to
   * the next tier.
   */
  size_t i = 0;
  uint16x8_t indices = {0, 1, 2, 3, 4, 5, 6, 7};
  uint16x8_t stride = vdupq_n_u16(8);
  uint16x8_t zero = vdupq_n_u16(0);
  uint16x8_t sentinel = vdupq_n_u16(UINT16_MAX);

  for (; i < max_value; i += 8) {
    uint16x8_t current_high_indices = indices;
    uint16x8_t current_high_counts = vld1q_u16(&sparse_counts[i]);

    uint16x8_t current_low_indices = indices;
    uint16x8_t current_low_counts = vld1q_u16(&sparse_counts[i]);

    // Before iterating, replace 0 counts in the low registers with UINT16_MAX
    // so empty indices in the sparse set do not become candidates.
    uint16x8_t zero_mask = vceqq_u16(current_low_counts, zero);
    current_low_counts = vbslq_u16(zero_mask, sentinel, current_low_counts);

    for (size_t j = 0; j < num_results; j++) {
      uint16x8_t gt_mask = vcgtq_u16(current_high_counts, top_counts[j]);
      uint16x8_t max_counts =
          vbslq_u16(gt_mask, current_high_counts, top_counts[j]);
      uint16x8_t max_indices =
          vbslq_u16(gt_mask, current_high_indices, top_indices[j]);
      current_high_counts =
          vbslq_u16(gt_mask, top_counts[j], current_high_counts);
      current_high_indices =
          vbslq_u16(gt_mask, top_indices[j], current_high_indices);
      top_counts[j] = max_counts;
      top_indices[j] = max_indices;

      uint16x8_t lt_mask = vcltq_u16(current_low_counts, bottom_counts[j]);
      uint16x8_t min_counts =
          vbslq_u16(lt_mask, current_low_counts, bottom_counts[j]);
      uint16x8_t min_indices =
          vbslq_u16(lt_mask, current_low_indices, bottom_indices[j]);
      current_low_counts =
          vbslq_u16(lt_mask, bottom_counts[j], current_low_counts);
      current_low_indices =
          vbslq_u16(lt_mask, bottom_indices[j], current_low_indices);
      bottom_counts[j] = min_counts;
      bottom_indices[j] = min_indices;
    }

    indices = vaddq_u16(indices, stride);
  }
  free(sparse_counts);

  // Store the resulting <num_results> * 8 candidates back into memory
  uint16_t final_high_counts[num_results][8];
  uint16_t final_high_indices[num_results][8];
  uint16_t final_low_counts[num_results][8];
  uint16_t final_low_indices[num_results][8];
  for (size_t i = 0; i < num_results; i++) {
    vst1q_u16(final_high_counts[i], top_counts[i]);
    vst1q_u16(final_high_indices[i], top_indices[i]);
    vst1q_u16(final_low_counts[i], bottom_counts[i]);
    vst1q_u16(final_low_indices[i], bottom_indices[i]);
  }

  /*
   * Step 4: Iterate over the remaining values the good old fashioned way to
   * produce <num_results> values.
   */
  uint16_t high_result_indices[num_results];
  uint16_t high_result_counts[num_results];
  uint16_t low_result_indices[num_results];
  uint16_t low_result_counts[num_results];
  for (size_t i = 0; i < num_results; i++) {
    high_result_indices[i] = 0;
    high_result_counts[i] = 0;
    low_result_indices[i] = UINT16_MAX;
    low_result_counts[i] = UINT16_MAX;
  }

  for (size_t i = 0; i < num_results; i++) {
    for (size_t j = 0; j < 8; j++) {
      uint16_t high_count = final_high_counts[i][j];
      uint16_t high_index = final_high_indices[i][j];
      uint16_t low_count = final_low_counts[i][j];
      uint16_t low_index = final_low_indices[i][j];
      for (size_t k = 0; k < num_results; k++) {
        if (high_result_counts[k] < high_count) {
          uint16_t carry_count = high_result_counts[k];
          uint16_t carry_index = high_result_indices[k];
          high_result_counts[k] = high_count;
          high_result_indices[k] = high_index;
          high_count = carry_count;
          high_index = carry_index;
        }
        if (low_result_counts[k] > low_count) {
          uint16_t carry_count = low_result_counts[k];
          uint16_t carry_index = low_result_indices[k];
          low_result_counts[k] = low_count;
          low_result_indices[k] = low_index;
          low_count = carry_count;
          low_index = carry_index;
        }
      }
    }
  }

  /*
   * Step 5: Print out the result
   */
  printf("%d highest occuring IDs: \n", num_results);
  uint32_t high_product = 1;
  for (size_t i = 0; i < num_results; i++) {
    printf("\t%d (%d)\n", high_result_indices[i], high_result_counts[i]);
    high_product *= high_result_indices[i];
  }
  printf("Product: %u\n", high_product);
  printf("%d lowest occuring IDs: \n", num_results);
  uint32_t low_product = 1;
  for (size_t i = 0; i < num_results; i++) {
    printf("\t%d (%d)\n", low_result_indices[i], low_result_counts[i]);
    low_product *= low_result_indices[i];
  }
  printf("Product: %u\n", low_product);
}
