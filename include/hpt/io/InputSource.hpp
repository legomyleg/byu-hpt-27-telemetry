#pragma once

#include <hpt/data/InertialMeasurement.hpp>
#include <variant>
#include <vector>
#include <hpt/data/DataContract.hpp>

namespace hpt::io {

using DataObject = std::variant<
    data::InertialMeasurement,
    data::RawInertialSample,
    data::BarometerSample,
    data::MagnetometerSample,
    data::GnssFix,
    data::EstimatedState,
    data::SystemStatus,
    data::FlightEvent
>;

using DataBatch = std::vector<DataObject>;

class InputSource {
public:
    virtual ~InputSource() = default;
    virtual DataBatch read_available() = 0;
};

} // namespace hpt::io
