#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef enum {
	ECU_CAR = 0,
	ECU_TRAIN,
	ECU_FORMULA,
	ECU_VESSEL,
	ECU_SPACECRAFT,
	ECU_AIRCRAFT,
	ECU_COUNT
} EcuId_t;

typedef enum {
	STATE_IDLE = 0,
	STATE_SYS_CHECK,
	STATE_NAVIGATE,
	STATE_AVOID,
	STATE_REVERSE,
	STATE_EMERGENCY,
	STATE_CHARGING,
	STATE_COUNT
} CarState_t;

typedef enum {
	TRAIN_DEPOT_IDLE = 0,
	TRAIN_DOOR_CONTROL,
	TRAIN_ACCELERATE,
	TRAIN_CRUISE,
	TRAIN_STATION_APPROACH,
	TRAIN_SWITCH_TRACK,
	TRAIN_OBSTACLE_BRAKE,
	TRAIN_SIGNAL_STOP,
	TRAIN_EMERGENCY_EVAC,
	TRAIN_STATE_COUNT
} TrainState_t;

typedef enum {
	F1_GARAGE_IDLE = 0,
	F1_FORMATION_LAP,
	F1_RACING_CRUISE,
	F1_ATTACK_ERS_DRS,
	F1_PIT_STOP,
	F1_SAFETY_CAR,
	F1_TIRE_DEGRADATION,
	F1_WET_WEATHER_MODE,
	F1_BRAKE_THERMAL_GUARD,
	F1_GEARBOX_LIMP_MODE,
	F1_EMERGENCY_STOP,
	F1_STATE_COUNT
} FormulaState_t;

typedef enum {
	VESSEL_PORT_IDLE = 0,
	VESSEL_PRE_SAIL_CHECK,
	VESSEL_TRANSIT_CRUISE,
	VESSEL_DYNAMIC_POSITIONING,
	VESSEL_OBSTACLE_MANEUVER,
	VESSEL_ROUGH_SEA_MODE,
	VESSEL_DOCKING_APPROACH,
	VESSEL_BILGE_ALARM,
	VESSEL_EMERGENCY_ANCHOR,
	VESSEL_STATE_COUNT
} VesselState_t;

typedef enum {
	SPACE_STANDBY = 0,
	SPACE_ATTITUDE_DETUMBLE,
	SPACE_SOLAR_POINTING,
	SPACE_ORBITAL_BURN,
	SPACE_PAYLOAD_IMAGING,
	SPACE_THERMAL_RADIATION_GUARD,
	SPACE_SAFE_MODE,
	SPACE_STATE_COUNT
} SpacecraftState_t;

typedef enum {
	AIR_STANDBY = 0,
	AIR_PRE_FLIGHT_CHECK,
	AIR_TAKEOFF_CLIMB,
	AIR_WAYPOINT_CRUISE,
	AIR_GUST_ALTITUDE_HOLD,
	AIR_RETURN_TO_HOME,
	AIR_EMERGENCY_LAND,
	AIR_STATE_COUNT
} AircraftState_t;

typedef int (*StateHandler)(void); //!!!!!

typedef struct {
	EcuId_t id;
	const char *name;
	int current_state;
	int state_count;
	StateHandler *table;
} EcuProfile_t;

int system_start_signal = 0;
int sensors_ok = 0;
int obstacle_detected = 0;
int dead_end_detected = 0;
int critical_battery_fault = 0;
int battery_low = 0;

int passenger_on_door = 0;
int available_road_to_speed = 0;
int train_on_station = 0;
int cruise_control_active = 0;
int approached_station = 0;
int is_track_ready = 0;
int is_track_exist = 0;
int obstacle_on_road = 0;
int stop_signal_active = 0;
int emergency_evac_mode_active = 0;

int race_start_signal = 0;
int grid_ready = 0;
int ers_ready = 0;
int drs_zone_active = 0;
int pit_requested = 0;
int safety_car_deployed = 0;
int tire_temp_critical = 0;
int rain_sensor_wet = 0;
int brake_temp_high = 0;
int gearbox_fault = 0;
int oil_pressure_ok = 0;
int powertrain_fault = 0;

int voyage_start_cmd = 0;
int propulsion_sensors_ok = 0;
int dp_hold_requested = 0;
int radar_sonar_obstacle = 0;
int high_wave_sea_state = 0;
int berth_approach_active = 0;
int bilge_water_high = 0;
int propulsion_critical_fault = 0;

int ground_cmd_active = 0;
int angular_rate_high = 0;
int battery_soc_low = 0;
int orbit_maneuver_due = 0;
int target_over_pass = 0;
int thermal_or_rad_alert = 0;
int avionics_critical_fault = 0;

int arm_command = 0;
int imu_gps_ready = 0;
int target_altitude_reached = 0;
int wind_gust_detected = 0;
int link_lost_or_low_bat = 0;
int actuator_or_esc_fault = 0;

int car_handle_idle(void){
	printf("[IDLE] System on standby. Waiting for start signal...\n");
	if (system_start_signal){
		return STATE_SYS_CHECK;
	}
	return STATE_IDLE;
}

int car_handle_sys_check(void){
	printf("[SYS_CHECK] Performing hardware and sensor calibration...\n");
	if (sensors_ok) {
		return STATE_NAVIGATE;
	} else {
		printf("[SYS_CHECK] Error: Sensors are not ready!\n");
		return STATE_EMERGENCY;
	}
}

int car_handle_navigate(void){
	printf("[NAVIGATE] Autonomous driving active, following route...\n");
	if(critical_battery_fault) return STATE_EMERGENCY;
	if(battery_low) return STATE_CHARGING;
	if(dead_end_detected) return STATE_REVERSE;
	if(obstacle_detected) return STATE_AVOID;
	return STATE_NAVIGATE;
}

int car_handle_avoid(void){
	printf("[AVOID] Obstacle detected! Executing safe maneuver...\n");
	return STATE_NAVIGATE;
}

int car_handle_reverse(void){
	printf("[REVERSE] Dead end! Shifting into reverse and backing up...\n");
	return STATE_NAVIGATE;
}

int car_handle_emergency(void){
	printf("[EMERGENCY] Critical fault! Motors stopped, safe mode active.\n");
	if (critical_battery_fault == 0){
		printf(">> [RESET] Fault resolved! Restarting system...\n");
		return STATE_IDLE;
	}
	return STATE_EMERGENCY;
}

int car_handle_charging(void){
	printf("[CHARGING] Battery is low! Redirecting to charging station...\n");
	if (!battery_low) {
		printf(">> [CHARGING] Battery fully charged. Resuming system check...\n");
		return STATE_SYS_CHECK;
	}
	return STATE_CHARGING;
}

StateHandler car_state_table[STATE_COUNT] = {
	car_handle_idle,
	car_handle_sys_check,
	car_handle_navigate,
	car_handle_avoid,
	car_handle_reverse,
	car_handle_emergency,
	car_handle_charging
};

int train_handle_depot_idle(void){
	if(emergency_evac_mode_active){
		printf(">>>[EVAC TRIGGERED] Emergency evacuation active from depot!\n");
		return TRAIN_EMERGENCY_EVAC;
	}
	if(system_start_signal){
		printf("[IDLE] Train will be moving...\n");
		return TRAIN_DOOR_CONTROL;
	}
	printf("[IDLE] Train is waiting in depot...\n");
	return TRAIN_DEPOT_IDLE;
}

int train_handle_door_control(void){
	if(emergency_evac_mode_active){
		printf(">>>[EVAC TRIGGERED] Emergency evacuation during door control!\n");
		return TRAIN_EMERGENCY_EVAC;
	}
	if(!(passenger_on_door) && train_on_station){
		printf("[DOOR CONTROL] Caution!!! Door is closing!!!\n");
		return TRAIN_ACCELERATE;
	}
	printf("[DOOR CONTROL] Waiting for safe door and station status...\n");
	return TRAIN_DOOR_CONTROL;
}

int train_handle_accelerate(void){
	if(emergency_evac_mode_active){
		printf(">>>[EVAC TRIGGERED] Emergency evacuation while accelerating!\n");
		return TRAIN_EMERGENCY_EVAC;
	}
	if(obstacle_on_road){
		printf(">>>[BRAKE TRIGGERED] Obstacle detected during acceleration!\n");
		return TRAIN_OBSTACLE_BRAKE;
	}
	if(stop_signal_active){
		printf(">>>[STOP TRIGGERED] Stop signal detected during acceleration!\n");
		return TRAIN_SIGNAL_STOP;
	}
	if(available_road_to_speed){
		printf(">>>[ACCELERATION : POSITIVE] Train's road is available to speed.\n");
		printf(">>>[CRUISE CONTROL : OFF]\n");
		return TRAIN_CRUISE;
	}
	printf(">>>[ACCELERATION : NULL] Road not available, returning to depot.\n");
	return TRAIN_DEPOT_IDLE;
}

int train_handle_cruise(void){
	if(emergency_evac_mode_active){
		printf(">>>[EVAC TRIGGERED] Emergency evacuation during cruise!\n");
		return TRAIN_EMERGENCY_EVAC;
	}
	if(obstacle_on_road){
		printf(">>>[BRAKE TRIGGERED] Obstacle detected during cruise!\n");
		return TRAIN_OBSTACLE_BRAKE;
	}
	if(stop_signal_active){
		printf(">>>[STOP TRIGGERED] Stop signal detected during cruise!\n");
		return TRAIN_SIGNAL_STOP;
	}
	if(approached_station){
		printf(">>>[APPROACH TRIGGERED] Approaching station from cruise...\n");
		return TRAIN_STATION_APPROACH;
	}
	if(is_track_exist){
		printf(">>>[SWITCH TRIGGERED] Track switch detected during cruise...\n");
		return TRAIN_SWITCH_TRACK;
	}
	if(cruise_control_active){
		printf("[CRUISE CONTROL : ON] Train can keep current speed.\n");
		return TRAIN_CRUISE;
	}
	printf(">>>[CRUISE CONTROL : OFF] Returning to acceleration.\n");
	return TRAIN_ACCELERATE;
}

int train_handle_station_approach(void){
	if(emergency_evac_mode_active){
		printf(">>>[EVAC TRIGGERED] Emergency evacuation near station!\n");
		return TRAIN_EMERGENCY_EVAC;
	}
	if(approached_station){
		printf("[APPROACHED STATION] Train approached a station...\n");
		printf(">>>[ACCELERATION : NEGATIVE]\n");
		return TRAIN_DOOR_CONTROL;
	}
	printf("[STATION APPROACH] No station ahead, returning to cruise.\n");
	return TRAIN_CRUISE;
}

int train_handle_switch_track(void){
	if(emergency_evac_mode_active){
		printf(">>>[EVAC TRIGGERED] Emergency evacuation at track switch!\n");
		return TRAIN_EMERGENCY_EVAC;
	}
	if(is_track_exist && is_track_ready){
		printf("[TRACK SWITCH] Train switches track...\n");
		return TRAIN_CRUISE;
	}
	if(is_track_exist && is_track_ready == 0){
		printf("[TRACK SWITCH : QUEUE] Track is not ready.Train will wait...\n");
		printf(">>>[CRUISE CONTROL : OFF]\n");
		printf(">>>[ACCELERATION : ZERO]\n");
		return TRAIN_SWITCH_TRACK;
	}
	printf("[TRACK SWITCH] Switching finished or no track, returning to cruise.\n");
	return TRAIN_CRUISE;
}

int train_handle_obstacle_brake(void){
	if(emergency_evac_mode_active){
		printf(">>>[EVAC TRIGGERED] Emergency evacuation during obstacle brake!\n");
		return TRAIN_EMERGENCY_EVAC;
	}
	if(obstacle_on_road){
		printf("[OBSTACLE BRAKE] Train detected an obstacle on its road and stopped.\n");
		printf(">>>[CRUISE CONTROL : DISABLED]\n");
		printf(">>>[ACCELERATION : NEGATIVE]\n");
		return TRAIN_OBSTACLE_BRAKE;
	}
	printf("[OBSTACLE BRAKE] Obstacle cleared, resuming acceleration.\n");
	return TRAIN_ACCELERATE;
}

int train_handle_signal_stop(void){
	if(emergency_evac_mode_active){
		printf(">>>[EVAC TRIGGERED] Emergency evacuation at stop signal!\n");
		return TRAIN_EMERGENCY_EVAC;
	}
	if(stop_signal_active){
		printf("[STOP] Train detected stop signal and stopped.\n");
		printf(">>>[CRUISE CONTROL : DISABLED]\n");
		printf(">>>[ACCELERATION : NEGATIVE]\n");
		return TRAIN_SIGNAL_STOP;
	}
	printf("[STOP] Signal clear, resuming acceleration.\n");
	return TRAIN_ACCELERATE;
}

int train_handle_emergency_evac(void){
	if(emergency_evac_mode_active){
		printf("[EMERGENCY - EVAC] Leave from train IMMEDIATELY!!!\n");
		printf(">>>[CRUISE CONTROL : OFF]\n");
		printf(">>>[ACCELERATION : ERROR]\n");
		return TRAIN_EMERGENCY_EVAC;
	}
	printf("[EMERGENCY - EVAC] Emergency cleared, returning to depot.\n");
	return TRAIN_DEPOT_IDLE;
}

StateHandler train_state_table[TRAIN_STATE_COUNT] = {
	train_handle_depot_idle,
	train_handle_door_control,
	train_handle_accelerate,
	train_handle_cruise,
	train_handle_station_approach,
	train_handle_switch_track,
	train_handle_obstacle_brake,
	train_handle_signal_stop,
	train_handle_emergency_evac
};

int f1_handle_garage_idle(void){
	if(powertrain_fault || !oil_pressure_ok){
		printf(">>>[FAULT TRIGGERED] Critical engine/oil pressure fault in garage! Switching to emergency stop.\n");
		return F1_EMERGENCY_STOP;
	}
	if(gearbox_fault){
		printf(">>>[GEARBOX ALERT] Gearbox sensor fault in garage! Entering limp mode.\n");
		return F1_GEARBOX_LIMP_MODE;
	}
	if(race_start_signal){
		printf("[GARAGE] Lights out / race procedure started! Entering formation lap.\n");
		return F1_FORMATION_LAP;
	}
	printf("[GARAGE] Car in garage. ECU standby, waiting for race start signal...\n");
	return F1_GARAGE_IDLE;
}

int f1_handle_formation_lap(void){
	if(powertrain_fault || !oil_pressure_ok){
		printf(">>>[FAULT TRIGGERED] Engine/oil fault on formation lap!\n");
		return F1_EMERGENCY_STOP;
	}
	if(gearbox_fault){
		printf(">>>[GEARBOX ALERT] Gearbox issue on formation lap!\n");
		return F1_GEARBOX_LIMP_MODE;
	}
	if(rain_sensor_wet){
		printf(">>>[WET TRIGGERED] Rain detected on formation lap! Switching to wet weather mode.\n");
		return F1_WET_WEATHER_MODE;
	}
	if(grid_ready){
		printf("[FORMATION LAP] Tires warmed up and grid position locked. Racing active!\n");
		return F1_RACING_CRUISE;
	}
	printf("[FORMATION LAP] Weaving to warm up tires & brakes before grid...\n");
	return F1_FORMATION_LAP;
}

int f1_handle_racing_cruise(void){
	if(powertrain_fault || !oil_pressure_ok){
		printf(">>>[FAULT TRIGGERED] Critical engine/ERS/oil fault during race!\n");
		return F1_EMERGENCY_STOP;
	}
	if(gearbox_fault){
		printf(">>>[GEARBOX ALERT] Gearbox fault detected! Limiting torque/gears.\n");
		return F1_GEARBOX_LIMP_MODE;
	}
	if(safety_car_deployed){
		printf(">>>[SC TRIGGERED] Safety car on track! Slowing down.\n");
		return F1_SAFETY_CAR;
	}
	if(rain_sensor_wet){
		printf(">>>[WET TRIGGERED] Track surface wet! Adjusting traction/throttle map.\n");
		return F1_WET_WEATHER_MODE;
	}
	if(brake_temp_high){
		printf(">>>[BRAKE GUARD] Front/rear brake discs overheating! Opening brake ducts.\n");
		return F1_BRAKE_THERMAL_GUARD;
	}
	if(pit_requested){
		printf(">>>[PIT TRIGGERED] Pit stop commanded by race engineer.\n");
		return F1_PIT_STOP;
	}
	if(tire_temp_critical){
		printf(">>>[TIRE ALERT] Tire wear/temp critical!\n");
		return F1_TIRE_DEGRADATION;
	}
	if(ers_ready && drs_zone_active){
		printf(">>>[ATTACK TRIGGERED] ERS + DRS available! Overtake mode engaged.\n");
		return F1_ATTACK_ERS_DRS;
	}
	printf("[RACING] Pushing on track at race pace...\n");
	return F1_RACING_CRUISE;
}

int f1_handle_attack_ers_drs(void){
	if(powertrain_fault || !oil_pressure_ok){
		printf(">>>[FAULT TRIGGERED] Powertrain/oil fault under full ERS/DRS load!\n");
		return F1_EMERGENCY_STOP;
	}
	if(safety_car_deployed){
		printf(">>>[SC TRIGGERED] Safety car deployed, aborting attack mode.\n");
		return F1_SAFETY_CAR;
	}
	if(brake_temp_high){
		printf(">>>[BRAKE GUARD] High braking energy after DRS zone! Cooling brakes.\n");
		return F1_BRAKE_THERMAL_GUARD;
	}
	if(ers_ready && drs_zone_active){
		printf("[ATTACK MODE] ERS deploying + DRS flap open! Maximum straight-line speed!\n");
		return F1_ATTACK_ERS_DRS;
	}
	printf("[ATTACK MODE] DRS closed or ERS depleted. Returning to racing pace.\n");
	return F1_RACING_CRUISE;
}

int f1_handle_pit_stop(void){
	if(powertrain_fault || !oil_pressure_ok){
		printf(">>>[FAULT TRIGGERED] Fault detected inside pit lane!\n");
		return F1_EMERGENCY_STOP;
	}
	if(pit_requested){
		printf("[PIT STOP] Pit lane speed limiter (80 km/h) active. Changing tires & front wing...\n");
		return F1_PIT_STOP;
	}
	printf("[PIT STOP] Pit service complete. Releasing car back to track.\n");
	return F1_RACING_CRUISE;
}

int f1_handle_safety_car(void){
	if(powertrain_fault || !oil_pressure_ok){
		printf(">>>[FAULT TRIGGERED] Fault under safety car conditions!\n");
		return F1_EMERGENCY_STOP;
	}
	if(pit_requested){
		printf(">>>[PIT TRIGGERED] Boxing under safety car window!\n");
		return F1_PIT_STOP;
	}
	if(safety_car_deployed){
		printf("[SAFETY CAR] Maintaining delta time and following safety car queue...\n");
		return F1_SAFETY_CAR;
	}
	printf("[SAFETY CAR] Safety car in this lap! Resuming racing pace.\n");
	return F1_RACING_CRUISE;
}

int f1_handle_tire_degradation(void){
	if(powertrain_fault || !oil_pressure_ok){
		printf(">>>[FAULT TRIGGERED] Fault during tire management!\n");
		return F1_EMERGENCY_STOP;
	}
	if(pit_requested){
		printf(">>>[PIT TRIGGERED] Boxing for fresh compound due to degradation.\n");
		return F1_PIT_STOP;
	}
	if(tire_temp_critical){
		printf("[TIRE DEGRADATION] Managing tire temps and saving rubber...\n");
		return F1_TIRE_DEGRADATION;
	}
	printf("[TIRE DEGRADATION] Tires stabilized. Returning to racing pace.\n");
	return F1_RACING_CRUISE;
}

int f1_handle_wet_weather_mode(void){
	if(powertrain_fault || !oil_pressure_ok){
		printf(">>>[FAULT TRIGGERED] Fault in wet conditions!\n");
		return F1_EMERGENCY_STOP;
	}
	if(rain_sensor_wet){
		printf("[WET MODE] Rain sensor active! High traction control, soft throttle, rain light ON.\n");
		return F1_WET_WEATHER_MODE;
	}
	printf("[WET MODE] Track drying. Switching back to racing pace.\n");
	return F1_RACING_CRUISE;
}

int f1_handle_brake_thermal_guard(void){
	if(powertrain_fault || !oil_pressure_ok){
		printf(">>>[FAULT TRIGGERED] Fault during brake thermal guard!\n");
		return F1_EMERGENCY_STOP;
	}
	if(brake_temp_high){
		printf("[BRAKE GUARD] Brake temperature critical! Bias shifted & lift-and-coast active.\n");
		return F1_BRAKE_THERMAL_GUARD;
	}
	printf("[BRAKE GUARD] Brake temperatures safe. Resuming racing pace.\n");
	return F1_RACING_CRUISE;
}

int f1_handle_gearbox_limp_mode(void){
	if(powertrain_fault || !oil_pressure_ok){
		printf(">>>[FAULT TRIGGERED] Escalated to full emergency stop!\n");
		return F1_EMERGENCY_STOP;
	}
	if(gearbox_fault){
		printf("[GEARBOX LIMP] Gearbox fault active! Locking safe gear ratio, returning to pit/garage.\n");
		return F1_GEARBOX_LIMP_MODE;
	}
	printf("[GEARBOX LIMP] Gearbox nominal again. Returning to racing pace.\n");
	return F1_RACING_CRUISE;
}

int f1_handle_emergency_stop(void){
	if(powertrain_fault || !oil_pressure_ok){
		printf("[EMERGENCY STOP] Red flag / fault active! Cutting ERS, fuel & shutting down engine.\n");
		return F1_EMERGENCY_STOP;
	}
	printf("[EMERGENCY STOP] Fault cleared. Returning to garage.\n");
	return F1_GARAGE_IDLE;
}

StateHandler f1_state_table[F1_STATE_COUNT] = {
	f1_handle_garage_idle,
	f1_handle_formation_lap,
	f1_handle_racing_cruise,
	f1_handle_attack_ers_drs,
	f1_handle_pit_stop,
	f1_handle_safety_car,
	f1_handle_tire_degradation,
	f1_handle_wet_weather_mode,
	f1_handle_brake_thermal_guard,
	f1_handle_gearbox_limp_mode,
	f1_handle_emergency_stop
};

int vessel_handle_port_idle(void){
	if(propulsion_critical_fault){
		printf(">>>[ANCHOR TRIGGERED] Critical propulsion fault at berth! Dropping emergency anchor.\n");
		return VESSEL_EMERGENCY_ANCHOR;
	}
	if(bilge_water_high){
		printf(">>>[BILGE ALERT] High bilge water detected in port! Activating bilge alarm & pumps.\n");
		return VESSEL_BILGE_ALARM;
	}
	if(voyage_start_cmd){
		printf("[PORT IDLE] Voyage command received! Starting pre-sail checks.\n");
		return VESSEL_PRE_SAIL_CHECK;
	}
	printf("[PORT IDLE] Vessel moored at dock. Waiting for voyage command...\n");
	return VESSEL_PORT_IDLE;
}

int vessel_handle_pre_sail_check(void){
	if(propulsion_critical_fault){
		printf(">>>[ANCHOR TRIGGERED] Critical fault during pre-sail check!\n");
		return VESSEL_EMERGENCY_ANCHOR;
	}
	if(bilge_water_high){
		printf(">>>[BILGE ALERT] Bilge water threshold exceeded before departure!\n");
		return VESSEL_BILGE_ALARM;
	}
	if(propulsion_sensors_ok){
		printf("[PRE-SAIL] Main thruster, rudder, IMU, and GPS nominal. Casting off to transit!\n");
		return VESSEL_TRANSIT_CRUISE;
	}
	printf("[PRE-SAIL] Sensor or thruster check failed! Holding at port idle.\n");
	return VESSEL_PORT_IDLE;
}

int vessel_handle_transit_cruise(void){
	if(propulsion_critical_fault){
		printf(">>>[ANCHOR TRIGGERED] Critical engine/thruster failure at sea!\n");
		return VESSEL_EMERGENCY_ANCHOR;
	}
	if(bilge_water_high){
		printf(">>>[BILGE ALERT] Water ingress / high bilge level during transit!\n");
		return VESSEL_BILGE_ALARM;
	}
	if(radar_sonar_obstacle){
		printf(">>>[AVOID TRIGGERED] Vessel/buoy detected on radar/sonar! Executing collision avoidance.\n");
		return VESSEL_OBSTACLE_MANEUVER;
	}
	if(high_wave_sea_state){
		printf(">>>[SEA STATE ALERT] High swells/wave roll detected! Switching to rough sea mode.\n");
		return VESSEL_ROUGH_SEA_MODE;
	}
	if(dp_hold_requested){
		printf(">>>[DP TRIGGERED] Station-keeping requested! Engaging Dynamic Positioning.\n");
		return VESSEL_DYNAMIC_POSITIONING;
	}
	if(berth_approach_active){
		printf(">>>[DOCKING TRIGGERED] Entering harbor approach corridor.\n");
		return VESSEL_DOCKING_APPROACH;
	}
	printf("[TRANSIT] Cruising along planned maritime route...\n");
	return VESSEL_TRANSIT_CRUISE;
}

int vessel_handle_dynamic_positioning(void){
	if(propulsion_critical_fault){
		printf(">>>[ANCHOR TRIGGERED] Thruster failure during Dynamic Positioning!\n");
		return VESSEL_EMERGENCY_ANCHOR;
	}
	if(bilge_water_high){
		printf(">>>[BILGE ALERT] Bilge alarm active while holding station!\n");
		return VESSEL_BILGE_ALARM;
	}
	if(dp_hold_requested){
		printf("[DP MODE] Holding GPS coordinates against wind and current...\n");
		return VESSEL_DYNAMIC_POSITIONING;
	}
	printf("[DP MODE] Station hold released. Returning to transit cruise.\n");
	return VESSEL_TRANSIT_CRUISE;
}

int vessel_handle_obstacle_maneuver(void){
	if(propulsion_critical_fault){
		printf(">>>[ANCHOR TRIGGERED] Propulsion fault during collision avoidance!\n");
		return VESSEL_EMERGENCY_ANCHOR;
	}
	if(bilge_water_high){
		printf(">>>[BILGE ALERT] Bilge alarm during obstacle maneuver!\n");
		return VESSEL_BILGE_ALARM;
	}
	if(radar_sonar_obstacle){
		printf("[OBSTACLE MANEUVER] Steering clear of radar/sonar target...\n");
		return VESSEL_OBSTACLE_MANEUVER;
	}
	printf("[OBSTACLE MANEUVER] Clear of obstacle. Resuming transit cruise.\n");
	return VESSEL_TRANSIT_CRUISE;
}

int vessel_handle_rough_sea_mode(void){
	if(propulsion_critical_fault){
		printf(">>>[ANCHOR TRIGGERED] Critical fault in rough seas!\n");
		return VESSEL_EMERGENCY_ANCHOR;
	}
	if(bilge_water_high){
		printf(">>>[BILGE ALERT] Heavy rolling triggered high bilge level!\n");
		return VESSEL_BILGE_ALARM;
	}
	if(high_wave_sea_state){
		printf("[ROUGH SEA] Reducing speed, stabilizing pitch/roll, heading into waves...\n");
		return VESSEL_ROUGH_SEA_MODE;
	}
	printf("[ROUGH SEA] Sea state calmed. Returning to normal transit.\n");
	return VESSEL_TRANSIT_CRUISE;
}

int vessel_handle_docking_approach(void){
	if(propulsion_critical_fault){
		printf(">>>[ANCHOR TRIGGERED] Propulsion fault near berth!\n");
		return VESSEL_EMERGENCY_ANCHOR;
	}
	if(bilge_water_high){
		printf(">>>[BILGE ALERT] Bilge alarm during docking approach!\n");
		return VESSEL_BILGE_ALARM;
	}
	if(berth_approach_active){
		printf("[DOCKING] Low-speed harbor maneuvering with bow/stern thrusters...\n");
		return VESSEL_DOCKING_APPROACH;
	}
	printf("[DOCKING] Berthing complete or aborted. Returning to port idle.\n");
	return VESSEL_PORT_IDLE;
}

int vessel_handle_bilge_alarm(void){
	if(propulsion_critical_fault){
		printf(">>>[ANCHOR TRIGGERED] Escalated to emergency anchor due to critical fault!\n");
		return VESSEL_EMERGENCY_ANCHOR;
	}
	if(bilge_water_high){
		printf("[BILGE ALARM] Bilge pumps running at full capacity! Monitoring water level...\n");
		return VESSEL_BILGE_ALARM;
	}
	printf("[BILGE ALARM] Bilge level normal. Returning to transit cruise.\n");
	return VESSEL_TRANSIT_CRUISE;
}

int vessel_handle_emergency_anchor(void){
	if(propulsion_critical_fault){
		printf("[EMERGENCY ANCHOR] Main drive cut! Anchor deployed, distress beacon active.\n");
		return VESSEL_EMERGENCY_ANCHOR;
	}
	printf("[EMERGENCY ANCHOR] Fault cleared. Returning to port idle.\n");
	return VESSEL_PORT_IDLE;
}

StateHandler vessel_state_table[VESSEL_STATE_COUNT] = {
	vessel_handle_port_idle,
	vessel_handle_pre_sail_check,
	vessel_handle_transit_cruise,
	vessel_handle_dynamic_positioning,
	vessel_handle_obstacle_maneuver,
	vessel_handle_rough_sea_mode,
	vessel_handle_docking_approach,
	vessel_handle_bilge_alarm,
	vessel_handle_emergency_anchor
};

int space_handle_standby(void){
	if(avionics_critical_fault){
		printf(">>>[SAFE TRIGGERED] Critical avionics fault in standby! Entering safe mode.\n");
		return SPACE_SAFE_MODE;
	}
	if(thermal_or_rad_alert){
		printf(">>>[GUARD TRIGGERED] Thermal/radiation spike in standby! Protecting bus.\n");
		return SPACE_THERMAL_RADIATION_GUARD;
	}
	if(angular_rate_high){
		printf(">>>[DETUMBLE TRIGGERED] High spin rate detected! Stabilizing attitude.\n");
		return SPACE_ATTITUDE_DETUMBLE;
	}
	if(ground_cmd_active){
		printf("[STANDBY] Ground telemetry link active. Checking solar orientation...\n");
		return SPACE_SOLAR_POINTING;
	}
	printf("[STANDBY] Spacecraft in low-activity orbit waiting for ground command...\n");
	return SPACE_STANDBY;
}

int space_handle_attitude_detumble(void){
	if(avionics_critical_fault){
		printf(">>>[SAFE TRIGGERED] Critical fault during detumble!\n");
		return SPACE_SAFE_MODE;
	}
	if(angular_rate_high){
		printf("[DETUMBLE] Reaction wheels & magnetorquers damping angular velocity...\n");
		return SPACE_ATTITUDE_DETUMBLE;
	}
	printf("[DETUMBLE] Attitude stabilized. Transitioning to solar pointing.\n");
	return SPACE_SOLAR_POINTING;
}

int space_handle_solar_pointing(void){
	if(avionics_critical_fault){
		printf(">>>[SAFE TRIGGERED] Fault during solar pointing!\n");
		return SPACE_SAFE_MODE;
	}
	if(thermal_or_rad_alert){
		printf(">>>[GUARD TRIGGERED] Solar flux / radiation alert while pointing sunward!\n");
		return SPACE_THERMAL_RADIATION_GUARD;
	}
	if(orbit_maneuver_due){
		printf(">>>[BURN TRIGGERED] Orbital burn window reached! Preparing thruster.\n");
		return SPACE_ORBITAL_BURN;
	}
	if(target_over_pass && !battery_soc_low){
		printf(">>>[IMAGING TRIGGERED] Target over ground/region & battery OK! Starting payload.\n");
		return SPACE_PAYLOAD_IMAGING;
	}
	if(battery_soc_low){
		printf("[SOLAR POINT] Battery low! Maximizing solar array power charge...\n");
		return SPACE_SOLAR_POINTING;
	}
	printf("[SOLAR POINT] Panels aligned with sun. Nominal bus power active.\n");
	return SPACE_STANDBY;
}

int space_handle_orbital_burn(void){
	if(avionics_critical_fault){
		printf(">>>[SAFE TRIGGERED] Propulsion/avionics fault during orbital burn!\n");
		return SPACE_SAFE_MODE;
	}
	if(orbit_maneuver_due){
		printf("[ORBITAL BURN] Firing main/RCS thruster for delta-v correction...\n");
		return SPACE_ORBITAL_BURN;
	}
	printf("[ORBITAL BURN] Burn complete. Returning to solar pointing.\n");
	return SPACE_SOLAR_POINTING;
}

int space_handle_payload_imaging(void){
	if(avionics_critical_fault){
		printf(">>>[SAFE TRIGGERED] Avionics fault during payload operation!\n");
		return SPACE_SAFE_MODE;
	}
	if(battery_soc_low){
		printf(">>>[SOLAR TRIGGERED] Battery dropped below threshold! Aborting payload.\n");
		return SPACE_SOLAR_POINTING;
	}
	if(target_over_pass){
		printf("[PAYLOAD] Capturing telemetry/imaging data over target zone...\n");
		return SPACE_PAYLOAD_IMAGING;
	}
	printf("[PAYLOAD] Pass completed. Returning to solar pointing.\n");
	return SPACE_SOLAR_POINTING;
}

int space_handle_thermal_radiation_guard(void){
	if(avionics_critical_fault){
		printf(">>>[SAFE TRIGGERED] Escalated to safe mode during thermal/radiation guard!\n");
		return SPACE_SAFE_MODE;
	}
	if(thermal_or_rad_alert){
		printf("[THERMAL/RAD GUARD] Heaters/louvers adjusted, ECC memory scrubbing active...\n");
		return SPACE_THERMAL_RADIATION_GUARD;
	}
	printf("[THERMAL/RAD GUARD] Environment nominal. Resuming solar pointing.\n");
	return SPACE_SOLAR_POINTING;
}

int space_handle_safe_mode(void){
	if(avionics_critical_fault){
		printf("[SAFE MODE] Non-essential loads off! Pointing beacon antenna toward Earth...\n");
		return SPACE_SAFE_MODE;
	}
	printf("[SAFE MODE] Critical fault cleared. Returning to standby.\n");
	return SPACE_STANDBY;
}

StateHandler spacecraft_state_table[SPACE_STATE_COUNT] = {
	space_handle_standby,
	space_handle_attitude_detumble,
	space_handle_solar_pointing,
	space_handle_orbital_burn,
	space_handle_payload_imaging,
	space_handle_thermal_radiation_guard,
	space_handle_safe_mode
};

int air_handle_standby(void){
	if(actuator_or_esc_fault){
		printf(">>>[EMERG TRIGGERED] Motor/ESC fault on ground! Locking emergency land state.\n");
		return AIR_EMERGENCY_LAND;
	}
	if(arm_command){
		printf("[STANDBY] Arm command received! Running pre-flight sensor checks...\n");
		return AIR_PRE_FLIGHT_CHECK;
	}
	printf("[STANDBY] Aircraft disarmed on runway/pad. Waiting for arm signal...\n");
	return AIR_STANDBY;
}

int air_handle_pre_flight_check(void){
	if(actuator_or_esc_fault){
		printf(">>>[EMERG TRIGGERED] Critical actuator fault during pre-flight!\n");
		return AIR_EMERGENCY_LAND;
	}
	if(imu_gps_ready){
		printf("[PRE-FLIGHT] IMU calibrated, barometer & GPS lock OK. Initiating takeoff!\n");
		return AIR_TAKEOFF_CLIMB;
	}
	printf("[PRE-FLIGHT] Waiting for GPS lock / IMU stabilization...\n");
	return AIR_PRE_FLIGHT_CHECK;
}

int air_handle_takeoff_climb(void){
	if(actuator_or_esc_fault){
		printf(">>>[EMERG TRIGGERED] Propulsion/ESC fault during climb!\n");
		return AIR_EMERGENCY_LAND;
	}
	if(link_lost_or_low_bat){
		printf(">>>[RTH TRIGGERED] Link lost or battery low during climb! Returning to home.\n");
		return AIR_RETURN_TO_HOME;
	}
	if(target_altitude_reached){
		printf("[TAKEOFF] Target altitude reached! Entering waypoint cruise.\n");
		return AIR_WAYPOINT_CRUISE;
	}
	printf("[TAKEOFF] Throttling up and climbing to mission altitude...\n");
	return AIR_TAKEOFF_CLIMB;
}

int air_handle_waypoint_cruise(void){
	if(actuator_or_esc_fault){
		printf(">>>[EMERG TRIGGERED] Critical flight fault in cruise!\n");
		return AIR_EMERGENCY_LAND;
	}
	if(link_lost_or_low_bat){
		printf(">>>[RTH TRIGGERED] Telemetry/RC lost or battery low! Engaging RTH.\n");
		return AIR_RETURN_TO_HOME;
	}
	if(wind_gust_detected){
		printf(">>>[GUST TRIGGERED] Strong crosswind/turbulence! Holding altitude & attitude.\n");
		return AIR_GUST_ALTITUDE_HOLD;
	}
	printf("[CRUISE] Following autonomous flight path to next waypoint...\n");
	return AIR_WAYPOINT_CRUISE;
}

int air_handle_gust_altitude_hold(void){
	if(actuator_or_esc_fault){
		printf(">>>[EMERG TRIGGERED] Fault under heavy wind load!\n");
		return AIR_EMERGENCY_LAND;
	}
	if(wind_gust_detected){
		printf("[GUST HOLD] Compensating pitch/roll/yaw against wind gusts...\n");
		return AIR_GUST_ALTITUDE_HOLD;
	}
	printf("[GUST HOLD] Air stabilized. Resuming waypoint cruise.\n");
	return AIR_WAYPOINT_CRUISE;
}

int air_handle_return_to_home(void){
	if(actuator_or_esc_fault){
		printf(">>>[EMERG TRIGGERED] Critical fault during RTH! Switching to emergency land.\n");
		return AIR_EMERGENCY_LAND;
	}
	if(link_lost_or_low_bat){
		printf("[RTH] Navigating back to home coordinates and descending...\n");
		return AIR_RETURN_TO_HOME;
	}
	printf("[RTH] Link restored and battery safe. Resuming waypoint cruise.\n");
	return AIR_WAYPOINT_CRUISE;
}

int air_handle_emergency_land(void){
	if(actuator_or_esc_fault){
		printf("[EMERGENCY LAND] Executing immediate controlled descent / kill motors on ground!\n");
		return AIR_EMERGENCY_LAND;
	}
	printf("[EMERGENCY LAND] Fault cleared. Returning to standby.\n");
	return AIR_STANDBY;
}

StateHandler aircraft_state_table[AIR_STATE_COUNT] = {
	air_handle_standby,
	air_handle_pre_flight_check,
	air_handle_takeoff_climb,
	air_handle_waypoint_cruise,
	air_handle_gust_altitude_hold,
	air_handle_return_to_home,
	air_handle_emergency_land
};

void update_active_ecu_signals(EcuId_t active) {
	if (active == ECU_CAR) {
		system_start_signal = rand() % 2;
		sensors_ok = rand() % 2;
		obstacle_detected = rand() % 2;
		dead_end_detected = rand() % 2;
		critical_battery_fault = (rand() % 10) == 0;
		battery_low = rand() % 2;
	} else if (active == ECU_TRAIN) {
		system_start_signal = rand() % 2;
		passenger_on_door = rand() % 2;
		available_road_to_speed = rand() % 2;
		train_on_station = rand() % 2;
		cruise_control_active = rand() % 2;
		approached_station = rand() % 2;
		is_track_ready = rand() % 2;
		is_track_exist = rand() % 2;
		obstacle_on_road = rand() % 2;
		stop_signal_active = rand() % 2;
		emergency_evac_mode_active = rand() % 2;
	} else if (active == ECU_FORMULA) {
		race_start_signal = rand() % 2;
		grid_ready = rand() % 2;
		ers_ready = rand() % 2;
		drs_zone_active = rand() % 2;
		pit_requested = rand() % 2;
		safety_car_deployed = rand() % 2;
		tire_temp_critical = rand() % 2;
		rain_sensor_wet = rand() % 2;
		brake_temp_high = rand() % 2;
		gearbox_fault = (rand() % 12) == 0;
		oil_pressure_ok = (rand() % 15) != 0;
		powertrain_fault = (rand() % 12) == 0;
	} else if (active == ECU_VESSEL) {
		voyage_start_cmd = rand() % 2;
		propulsion_sensors_ok = rand() % 2;
		dp_hold_requested = rand() % 2;
		radar_sonar_obstacle = rand() % 2;
		high_wave_sea_state = rand() % 2;
		berth_approach_active = rand() % 2;
		bilge_water_high = (rand() % 10) == 0;
		propulsion_critical_fault = (rand() % 12) == 0;
	} else if (active == ECU_SPACECRAFT) {
		ground_cmd_active = rand() % 2;
		angular_rate_high = (rand() % 8) == 0;
		battery_soc_low = rand() % 2;
		orbit_maneuver_due = (rand() % 7) == 0;
		target_over_pass = rand() % 2;
		thermal_or_rad_alert = (rand() % 9) == 0;
		avionics_critical_fault = (rand() % 14) == 0;
	} else if (active == ECU_AIRCRAFT) {
		arm_command = rand() % 2;
		imu_gps_ready = rand() % 2;
		target_altitude_reached = rand() % 2;
		wind_gust_detected = (rand() % 6) == 0;
		link_lost_or_low_bat = (rand() % 8) == 0;
		actuator_or_esc_fault = (rand() % 14) == 0;
	}
}

int main(void){
	srand((unsigned int)time(NULL));
	system("COLOR D");

	EcuProfile_t ecus[ECU_COUNT] = {
		{ ECU_CAR,        "AUTONOMOUS_CAR_ECU", 0, STATE_COUNT,          car_state_table },
		{ ECU_TRAIN,      "AUTONOMOUS_TRAIN_ECU", 0, TRAIN_STATE_COUNT,    train_state_table },
		{ ECU_FORMULA,    "FORMULA_ECU",          0, F1_STATE_COUNT,       f1_state_table },
		{ ECU_VESSEL,     "VESSEL_USV_ECU",       0, VESSEL_STATE_COUNT,   vessel_state_table },
		{ ECU_SPACECRAFT, "SPACECRAFT_ECU",       0, SPACE_STATE_COUNT,    spacecraft_state_table },
		{ ECU_AIRCRAFT,   "AIRCRAFT_UAV_ECU",     0, AIR_STATE_COUNT,      aircraft_state_table }
	};

	EcuId_t active_ecu = ECU_CAR;
	int step;

	printf("--- Unified 6-ECU Master Controller Started ---\n");

	for(step = 1; step <= 120; step++){
		if (step % 20 == 0) {
			EcuId_t prev_ecu = active_ecu;
			active_ecu = (EcuId_t)((active_ecu + 1) % ECU_COUNT);
			printf("\n>>> [ECU SWITCH] %s -> %s\n", ecus[prev_ecu].name, ecus[active_ecu].name);
		}

		update_active_ecu_signals(active_ecu);

		EcuProfile_t *cur = &ecus[active_ecu];
		int prev_state = cur->current_state;
		int next_state = cur->table[prev_state]();

		if (next_state >= 0 && next_state < cur->state_count) {
			cur->current_state = next_state;
		}

		printf("[STEP %03d | %s] state %d -> %d\n", step, cur->name, prev_state, cur->current_state);
	}

	return 0;
}
