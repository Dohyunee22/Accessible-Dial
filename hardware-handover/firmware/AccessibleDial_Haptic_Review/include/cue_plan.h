#pragma once
#include "virtual_dial.h"
// Abstract, PC-only feedback intent. No magnitude, torque, PWM, timing or hardware API.
namespace preview {
enum class Cue { None, Request, Applied, LowerLimit, UpperLimit, LinkUnavailable, SensorUnavailable, SyncRequired, ProfileChanged, InvalidInput, Recovered };
inline Cue cueFor(const Observation& o){
 if(!o.link)return Cue::LinkUnavailable;
 if(!o.sensor)return Cue::SensorUnavailable;
 if(!o.synchronized)return Cue::SyncRequired;
 if(o.label=="PREVIEW_LOGICAL_LIMIT")return o.desired==0?Cue::LowerLimit:o.desired==100?Cue::UpperLimit:Cue::None;
 if(o.label=="PREVIEW_REQUEST_CHANGED")return Cue::Request;
 if(o.label=="PREVIEW_SYNTHETIC_APPLIED")return Cue::Applied;
 if(o.label=="PREVIEW_PROFILE_CHANGED")return Cue::ProfileChanged;
 if(o.label=="PREVIEW_INVALID_ANGLE"||o.label=="PREVIEW_INVALID_PROFILE"||o.label=="PREVIEW_INVALID_VALUE")return Cue::InvalidInput;
 if(o.label=="PREVIEW_SYNTHETIC_SYNC"||o.label=="PREVIEW_SENSOR_RESTORED")return Cue::Recovered;
 return Cue::None;
}
inline const char* cueName(Cue c){switch(c){
 case Cue::Request:return "REQUEST_CHANGED";case Cue::Applied:return "SYNTHETIC_APPLIED";
 case Cue::LowerLimit:return "LOWER_LOGICAL_LIMIT";case Cue::UpperLimit:return "UPPER_LOGICAL_LIMIT";
 case Cue::LinkUnavailable:return "LINK_UNAVAILABLE";case Cue::SensorUnavailable:return "SENSOR_UNAVAILABLE";
 case Cue::SyncRequired:return "SYNC_REQUIRED";case Cue::ProfileChanged:return "PROFILE_CHANGED";
 case Cue::InvalidInput:return "INVALID_INPUT";case Cue::Recovered:return "RECOVERED";default:return "NONE";
}}
}
