#include <arm_neon.h>
#include <stdbool.h>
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
   * Step 3: Iterate through the counts and find the <num_results> highest
   * occurring IDs.
   *
   * I wanted to try a SIMD approach, so this next part produces <num_results> *
   * 8 candidates that we'll clean up with a quick scalar loop later.
   */

  // Vector storage for the <num_results> highest counts across 8 lanes
  uint16x8_t top_counts[num_results];
  uint16x8_t top_indices[num_results];
  for (size_t i = 0; i < num_results; i++) {
    top_counts[i] = vdupq_n_u16(0);
    top_indices[i] = vdupq_n_u16(0);
  }

  /*
   * For each group of 8 counts, we'll load the counts and indices into vectors,
   * then iterate over the <num_results> top vectors. For each tier, we create a
   * greater-than mask, then use that to assign the max counts/indices back to
   * that tier and assign the min counts/indices into a carry over to compare to
   * the next tier.
   */
  size_t i = 0;
  uint16x8_t indices = {0, 1, 2, 3, 4, 5, 6, 7};
  uint16x8_t stride = vdupq_n_u16(8);
  for (; i < max_value; i += 8) {
    uint16x8_t current_indices = indices;
    uint16x8_t current_counts = vld1q_u16(&sparse_counts[i]);

    for (size_t j = 0; j < num_results; j++) {
      uint16x8_t mask = vcgtq_u16(current_counts, top_counts[j]);
      uint16x8_t max_counts = vbslq_u16(mask, current_counts, top_counts[j]);
      uint16x8_t max_indices = vbslq_u16(mask, current_indices, top_indices[j]);
      current_counts = vbslq_u16(mask, top_counts[j], current_counts);
      current_indices = vbslq_u16(mask, top_indices[j], current_indices);
      top_counts[j] = max_counts;
      top_indices[j] = max_indices;
    }

    indices = vaddq_u16(indices, stride);
  }
  free(sparse_counts);

  // Store the resulting <num_results> * 8 candidates back into memory
  uint16_t final_counts[num_results][8];
  uint16_t final_indices[num_results][8];
  for (size_t i = 0; i < num_results; i++) {
    vst1q_u16(final_counts[i], top_counts[i]);
    vst1q_u16(final_indices[i], top_indices[i]);
  }

  /*
   * Step 4: Iterate over the remaining values the good old fashioned way to
   * produce <num_results> values.
   */
  uint16_t result_indices[num_results];
  uint16_t result_counts[num_results];
  for (size_t i = 0; i < num_results; i++) {
    result_indices[i] = 0;
    result_counts[i] = 0;
  }

  for (size_t i = 0; i < num_results; i++) {
    for (size_t j = 0; j < 8; j++) {
      uint16_t count = final_counts[i][j];
      uint16_t index = final_indices[i][j];
      for (size_t k = 0; k < num_results; k++) {
        if (result_counts[k] < count) {
          uint16_t carry_count = result_counts[k];
          uint16_t carry_index = result_indices[k];
          result_counts[k] = count;
          result_indices[k] = index;
          count = carry_count;
          index = carry_index;
        }
      }
    }
  }

  /*
   * Step 5: Print out the result
   */
  printf("Top %d IDs: \n", num_results);
  uint32_t product = 1;
  for (size_t i = 0; i < num_results; i++) {
    printf("\t%d (%d)\n", result_indices[i], result_counts[i]);
    product *= result_indices[i];
  }
  printf("Product: %u\n", product);
}
