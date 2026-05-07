#ifndef THIRD_PARTY_WASM_TUTORIAL_CPP_APP_CAR_WASH_H_
#define THIRD_PARTY_WASM_TUTORIAL_CPP_APP_CAR_WASH_H_

#include <string>
#include <vector>

enum class serviceCategory
{
  kExterior = 0,
  kInterior = 1,
  kFullDetail = 2
};

enum class appointmentStatus
{
  kScheduled = 0,
  kInProgress = 1,
  kCompleted = 2,
  kCancelled = 3
};

struct service
{
  int id;
  std::string name;
  serviceCategory category;
  int duration_minutes;
  float price;
};

struct car
{
  int id;
  std::string license_plate;
  std::string make_model;
  float dimensions[3];

  static car *create_premium_package_car(int id, const std::string &plate, const std::string &model);
};

struct customer
{
  int id;
  std::string full_name;
  std::string contact_number;
  std::vector<int> registered_cars;
};

struct appointment
{
  int id;
  int customer_id;
  int car_id;
  int service_id;
  appointmentStatus status;
  int timestamp;
};

struct carWashSystem
{
  std::vector<service> available_services;
  std::vector<customer> current_customers;
  std::vector<car> current_cars;
  std::vector<appointment> appointments;
};

void initialize_system(carWashSystem *sys);
customer *register_customer(carWashSystem *sys, const std::string &name, const std::string &phone);
car *register_car(carWashSystem *sys, int customer_id, const std::string &plate, const std::string &model);
appointment *book_appointment(carWashSystem *sys, int customer_id, int car_id, int service_id, int time);
bool complete_appointment(carWashSystem *sys, int appointment_id);

const char *get_service_description_c_str(serviceCategory category);
bool validate_promo_code(const char *promo_code);

#endif // THIRD_PARTY_WASM_TUTORIAL_CPP_APP_CAR_WASH_H_
