#include "car_wash.h"

#include <iostream>
#include <cstring>
#include <string>

void initialize_system(carWashSystem *sys)
{
  sys->available_services.push_back({1, "Basic Exterior Wash", serviceCategory::kExterior, 15, 10.0f});
  sys->available_services.push_back({2, "Deluxe Interior & Exterior", serviceCategory::kInterior, 30, 25.0f});
  sys->available_services.push_back({3, "Premium Full Detailing", serviceCategory::kFullDetail, 60, 75.0f});
  std::cout << "[CarWashSystem] System seeded with standard services." << std::endl;
}

customer *register_customer(carWashSystem *sys, const std::string &name, const std::string &phone)
{
  int id = sys->current_customers.size() + 1;
  sys->current_customers.push_back({id, name, phone, {}});
  customer *p = &sys->current_customers.back();
  std::cout << "[Memory Track] register_customer allocated underlying customer struct in the WASM Memory stack at ptr=" << static_cast<void *>(p) << std::endl;
  return p;
}

car *register_car(carWashSystem *sys, int customer_id, const std::string &plate, const std::string &model)
{
  for (auto &cust : sys->current_customers)
  {
    if (cust.id == customer_id)
    {
      int car_id = sys->current_cars.size() + 1;
      sys->current_cars.push_back({car_id, plate, model});
      cust.registered_cars.push_back(car_id);
      car *p = &sys->current_cars.back();
      std::cout << "[Memory Track] register_car allocated underlying car struct in the WASM Memory stack at ptr=" << static_cast<void *>(p) << std::endl;
      return p;
    }
  }
  return nullptr;
}

appointment *book_appointment(carWashSystem *sys, int customer_id, int car_id, int service_id, int time)
{
  int app_id = sys->appointments.size() + 1;
  sys->appointments.push_back({app_id, customer_id, car_id, service_id, appointmentStatus::kScheduled, time});
  appointment *p = &sys->appointments.back();
  std::cout << "[CarWashSystem] Booked appointment #" << app_id << " for car #" << car_id << std::endl;
  std::cout << "[Memory Track] book_appointment allocated underlying appointment struct in the WASM Memory stack at ptr=" << static_cast<void *>(p) << std::endl;
  return p;
}

bool complete_appointment(carWashSystem *sys, int appointment_id)
{
  for (auto &app : sys->appointments)
  {
    if (app.id == appointment_id)
    {
      app.status = appointmentStatus::kCompleted;
      std::cout << "[CarWashSystem] Completed appointment #" << appointment_id << std::endl;
      return true;
    }
  }
  return false;
}

const char *get_service_description_c_str(serviceCategory category)
{
  switch (category)
  {
  case serviceCategory::kExterior:
    return "Exterior Polish: Includes foam bath, high-pressure rinse, and clear-coat protectant.";
  case serviceCategory::kInterior:
    return "Interior Detail: Includes deep vacuuming, upholstery treatment, and leather conditioning.";
  case serviceCategory::kFullDetail:
    return "Full Detailing: Combines exterior gloss enhancement with complete interior sanitization and dressing.";
  }
  return "Unknown service configuration.";
}

car *car::create_premium_package_car(int id, const std::string &plate, const std::string &model)
{
  car *p = new car{id, plate, model, {4.8f, 2.0f, 1.5f}};
  std::cout << "[WASM Heap] Allocated premium car dynamically via take_ownership at ptr=" << static_cast<void *>(p) << std::endl;
  return p;
}

bool validate_promo_code(const char *promo_code)
{
  if (!promo_code)
    return false;
  std::cout << "[System] Validating raw c-string promo code: " << promo_code << std::endl;
  return std::strcmp(promo_code, "CLEAN2026") == 0;
}
