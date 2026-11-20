#pragma once

// Source: Defining the Data Contract Between Air Unit and Ground Station
// https://www.notion.so/40088a0a7a1b801e8575e64f997586f4
// Contract types use the existing hpt::data namespace in this repository.
//
// These describe what the data means, not how it's laid out in a packet.
// MAVLink handles the encoding, so we never send raw struct memory.
// It also takes care of message type, sender ID, sequence and CRC.
//
// Body vectors are in the rocket's body axes after mounting correction,
// using RocketPy's convention (+Z out the nose).
// ENU vectors are all in one fixed frame at the launch site.
// Mounting transforms and the launch origin get recorded with each session.
//
// valid_fields holds the ValidField bits for that struct.
// If a bit isn't set, that value isn't usable and should be ignored.
// Uncertainty fields are standard deviations, not variances.

#include <hpt/data/AxisMask.hpp>
#include <hpt/data/BarometerSample.hpp>
#include <hpt/data/BodyToEnuQuaternion.hpp>
#include <hpt/data/EstimatedState.hpp>
#include <hpt/data/FlightEvent.hpp>
#include <hpt/data/GeodeticPosition.hpp>
#include <hpt/data/GnssFix.hpp>
#include <hpt/data/GroundReceiveInfo.hpp>
#include <hpt/data/InertialMeasurement.hpp>
#include <hpt/data/MagnetometerSample.hpp>
#include <hpt/data/MessageTime.hpp>
#include <hpt/data/RawInertialSample.hpp>
#include <hpt/data/SystemStatus.hpp>
#include <hpt/data/Vec3.hpp>
#include <hpt/data/VelocityEnu.hpp>
