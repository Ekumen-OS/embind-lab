#include <emscripten/bind.h>
#include <string>
#include <vector>

#include "cpp_app/car_wash.h"

using namespace emscripten;

// ====================
// Vector registrations
// ====================
EMSCRIPTEN_REGISTER_VECTOR(int)
EMSCRIPTEN_REGISTER_VECTOR(service)
EMSCRIPTEN_REGISTER_VECTOR(customer)
EMSCRIPTEN_REGISTER_VECTOR(car)
EMSCRIPTEN_REGISTER_VECTOR(appointment)

// ====================
// Enum registrations
// ====================
EMSCRIPTEN_BINDINGS(serviceCategory)
{
  enum_<serviceCategory>("serviceCategory")
    .value("kExterior", serviceCategory::kExterior)
    .value("kInterior", serviceCategory::kInterior)
    .value("kFullDetail", serviceCategory::kFullDetail);
}

EMSCRIPTEN_BINDINGS(appointmentStatus)
{
  enum_<appointmentStatus>("appointmentStatus")
    .value("kScheduled", appointmentStatus::kScheduled)
    .value("kInProgress", appointmentStatus::kInProgress)
    .value("kCompleted", appointmentStatus::kCompleted)
    .value("kCancelled", appointmentStatus::kCancelled);
}

// ====================
// Struct bindings
// ====================
EMSCRIPTEN_BINDINGS(service)
{
  class_<service>("service")
    .constructor<>()
    .property("id", &service::id)
    .property("name", &service::name)
    .property("category", &service::category)
    .property("duration_minutes", &service::duration_minutes)
    .property("price", &service::price);
}

EMSCRIPTEN_BINDINGS(car)
{
  class_<car>("car")
    .constructor<>()
    .property("id", &car::id)
    .property("license_plate", &car::license_plate)
    .property("make_model", &car::make_model);
}

EMSCRIPTEN_BINDINGS(customer)
{
  class_<customer>("customer")
    .constructor<>()
    .property("id", &customer::id)
    .property("full_name", &customer::full_name)
    .property("contact_number", &customer::contact_number)
    .property("registered_cars", &customer::registered_cars);
}

EMSCRIPTEN_BINDINGS(appointment)
{
  class_<appointment>("appointment")
    .constructor<>()
    .property("id", &appointment::id)
    .property("customer_id", &appointment::customer_id)
    .property("car_id", &appointment::car_id)
    .property("service_id", &appointment::service_id)
    .property("status", &appointment::status)
    .property("timestamp", &appointment::timestamp);
}

EMSCRIPTEN_BINDINGS(carWashSystem)
{
  class_<carWashSystem>("carWashSystem")
    .constructor<>()
    .property("available_services", &carWashSystem::available_services)
    .property("current_customers", &carWashSystem::current_customers)
    .property("current_cars", &carWashSystem::current_cars)
    .property("appointments", &carWashSystem::appointments);
}

// ====================
// Global functions
// ====================
EMSCRIPTEN_BINDINGS(carWashFunctions)
{
  // Initialize system - takes raw pointer
  function("initialize_system", &initialize_system);

  // Complete appointment returns bool
  function("complete_appointment", &complete_appointment);

  // Functions returning const char* - Embind converts to JS strings
  function("get_service_description_c_str",
           &get_service_description_c_str,
           allow_raw_pointers());

  function("validate_promo_code", &validate_promo_code);
}

// Smart pointer constructors must be in their own binding block
EMSCRIPTEN_BINDINGS(smartPtrConstructors)
{
  class_<customer, base<customer>>("customer")
    .smart_ptr_constructor("register_customer",
                           &register_customer);

  class_<car, base<car>>("car")
    .smart_ptr_constructor("register_car",
                           &register_car);

  class_<appointment, base<appointment>>("appointment")
    .smart_ptr_constructor("book_appointment",
                           &book_appointment);
}