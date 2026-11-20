#include <hpt/data/MessageTime.hpp>
#include <vector>


std::vector<int> findNonIncreasingSamples(
    const std::vector<hpt::data::MessageTime>& samples){

        std::vector<int> bad_indices; //This is the vector that will store the indices of bad timestamps
        std::uint64_t largest_timestamp;

        if (samples.empty()){
            return bad_indices;
        }
        largest_timestamp = samples[0].time_us;
        for (int i = 1; i < samples.size(); i++){
            // A new boot starts a new timestamp sequence.
            if (samples[i].boot_id != samples[i - 1].boot_id){
                largest_timestamp = samples[i].time_us;
                continue;
            }
            std::uint64_t current_timestamp = samples[i].time_us;
            if (current_timestamp > largest_timestamp){
                largest_timestamp = current_timestamp;
            }
            else {
                bad_indices.push_back(i);
            }
        }
        return bad_indices;
    }
