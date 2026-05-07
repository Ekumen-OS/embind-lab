#include <emscripten.h>
#include <emscripten/bind.h>
#include <emscripten/val.h>

#include <cstdint>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "cpp_app/car_wash.h"

using emscripten::enum_;
using emscripten::function;
using emscripten::val;
using emscripten::class_;
using emscripten::register_vector;

EMSCRIPTEN_DECLARE_VAL_TYPE(String);

template <typename T>
class WasmBuffer {
 public:
  explicit WasmBuffer(int element_count = 0) {
    data_.resize(element_count);
  }

  int GetElementCount() const {
    return data_.size();
  }

  uintptr_t GetPointer() {
    return reinterpret_cast<uintptr_t>(data_.data());
  }

  emscripten::val GetView() {
    return emscripten::val(emscripten::typed_memory_view(
        data_.size(), data_.data()));
  }

  T* data() { return data_.data(); }

 private:
  std::vector<T> data_;
};

// Capitalized Wrappers mapping explicitly to the underlying pointer structures
class CustomerWrapper {
 public:
  CustomerWrapper() : ptr_(nullptr) {
    std::cout << "[Memory Track] CustomerWrapper Default Constructor: this=" << this << std::endl;
  }
  explicit CustomerWrapper(customer* ptr) : ptr_(ptr) {
    std::cout << "[Memory Track] CustomerWrapper wrapping explicit ptr_=" << ptr_ << " into this=" << this << std::endl;
  }
  CustomerWrapper(const CustomerWrapper& other) : ptr_(other.ptr_) {
    std::cout << "[Memory Track] CustomerWrapper Copy Constructor (Shallow) into WASM Memory Heap. Copying ptr_=" << ptr_ << " to new this=" << this << std::endl;
  }
  ~CustomerWrapper() {
    delete ptr_;
    std::cout << "[Memory Track] CustomerWrapper Destructor: freeing ptr_=" << ptr_ << std::endl;
    std::cout << "[Memory Track] CustomerWrapper Destructor: freeing this=" << this << std::endl;
  }

  int GetId() const { return ptr_ ? ptr_->id : -1; }
  std::string GetName() const { return ptr_ ? ptr_->full_name : ""; }

 private:
  customer* ptr_;
};

class CarWrapper {
 public:
  CarWrapper() : ptr_(nullptr) {
    std::cout << "[Memory Track] CarWrapper Default Constructor: this=" << this << std::endl;
  }
  explicit CarWrapper(car* ptr) : ptr_(ptr) {
    std::cout << "[Memory Track] CarWrapper wrapping explicit ptr_=" << ptr_ << " into this=" << this << std::endl;
  }
  CarWrapper(const CarWrapper& other) : ptr_(other.ptr_) {
    std::cout << "[Memory Track] CarWrapper Copy Constructor (Shallow) into WASM Memory Heap. Copying ptr_=" << ptr_ << " to new this=" << this << std::endl;
  }
  ~CarWrapper() {
    delete ptr_;
    std::cout << "[Memory Track] CarWrapper Destructor: freeing ptr_=" << ptr_ << std::endl;
    std::cout << "[Memory Track] CarWrapper Destructor: freeing this=" << this << std::endl;
  }

  int GetId() const { return ptr_ ? ptr_->id : -1; }
  std::string GetLicensePlate() const { return ptr_ ? ptr_->license_plate : ""; }
  std::string GetModel() const { return ptr_ ? ptr_->make_model : ""; }
  emscripten::val GetDimensions() const {
    return emscripten::val(emscripten::typed_memory_view(3, ptr_ ? ptr_->dimensions : nullptr));
  }

  static std::unique_ptr<CarWrapper> CreatePremiumPackageCar(int id, std::string plate, std::string model) {
    car* p = car::create_premium_package_car(id, plate, model);
    return std::make_unique<CarWrapper>(p);
  }

 private:
  car* ptr_;
};

class AppointmentWrapper {
 public:
  AppointmentWrapper() : ptr_(nullptr) {
    std::cout << "[Memory Track] AppointmentWrapper Default Constructor: this=" << this << std::endl;
  }
  explicit AppointmentWrapper(appointment* ptr) : ptr_(ptr) {
    std::cout << "[Memory Track] AppointmentWrapper wrapping explicit ptr_=" << ptr_ << " into this=" << this << std::endl;
  }
  AppointmentWrapper(const AppointmentWrapper& other) : ptr_(other.ptr_) {
    std::cout << "[Memory Track] AppointmentWrapper Copy Constructor (Shallow) into WASM Memory Heap. Copying ptr_=" << ptr_ << " to new this=" << this << std::endl;
  }
  ~AppointmentWrapper() {
    delete ptr_;
    std::cout << "[Memory Track] AppointmentWrapper Destructor: freeing ptr_=" << ptr_ << std::endl;
    std::cout << "[Memory Track] AppointmentWrapper Destructor: freeing this=" << this << std::endl;
  }

  int GetId() const { return ptr_ ? ptr_->id : -1; }
  int GetStatus() const { return ptr_ ? static_cast<int>(ptr_->status) : -1; }

 private:
  appointment* ptr_;
};

class ServiceWrapper {
 public:
  ServiceWrapper() : ptr_(nullptr) {
    std::cout << "[Memory Track] ServiceWrapper Default Constructor: this=" << this << std::endl;
  }
  explicit ServiceWrapper(service* ptr) : ptr_(ptr) {
    std::cout << "[Memory Track] ServiceWrapper wrapping explicit ptr_=" << ptr_ << " into this=" << this << std::endl;
  }
  ServiceWrapper(const ServiceWrapper& other) : ptr_(other.ptr_) {
    std::cout << "[Memory Track] ServiceWrapper Copy Constructor (Shallow) into WASM Memory Heap. Copying ptr_=" << ptr_ << " to new this=" << this << std::endl;
  }
  ~ServiceWrapper() {
    delete ptr_;
    std::cout << "[Memory Track] AppointmentWrapper Destructor: freeing ptr_=" << ptr_ << std::endl;
    std::cout << "[Memory Track] ServiceWrapper Destructor: freeing this=" << this << std::endl;
  }

  int GetId() const { return ptr_ ? ptr_->id : -1; }
  std::string GetName() const { return ptr_ ? ptr_->name : ""; }
  float GetPrice() const { return ptr_ ? ptr_->price : 0.0f; }

 private:
  service* ptr_;
};

class CarWashSystemWrapper {
 public:
  CarWashSystemWrapper() {
    ptr_ = new carWashSystem();
    initialize_system(ptr_);
  }
  emscripten::val GetPricingMatrix() const {
    std::cout << "[Memory Track] Returning flat 3x4 pricing matrix as a row-major TypedArray view..." << std::endl;
    static const float pricing_data[12] = {
      10.0f, 12.5f, 15.0f, 18.0f,
      25.0f, 28.5f, 32.0f, 35.0f,
      50.0f, 55.0f, 60.0f, 65.0f
    };
    return emscripten::val(emscripten::typed_memory_view(12, pricing_data));
  }

  void FillDailyRevenueList(WasmBuffer<int>& out_buffer) const {
    std::cout << "[Memory Track] Modifying array out-parameter via zero-copy TypedArray writing..." << std::endl;
    int* buffer = out_buffer.data();
    std::cout << "[Memory Track] Buffer values before write: buffer[0]=" << buffer[0] << ", buffer[1]=" << buffer[1] << ", buffer[2]=" << buffer[2] << std::endl;
    buffer[0] = 1250;
    buffer[1] = 3400;
    buffer[2] = 2100;
  }

  ~CarWashSystemWrapper() {
    delete ptr_;
    std::cout << "[Memory Track] CarWashSystemWrapper Destructor: freeing ptr_=" << ptr_ << std::endl;
  }

  CustomerWrapper RegisterCustomer(std::string name, std::string phone) {
    customer* c = register_customer(ptr_, name, phone);
    return CustomerWrapper(c);
  }

  CarWrapper RegisterCar(const CustomerWrapper& customer_obj, std::string plate, std::string model) {
    car* v = register_car(ptr_, customer_obj.GetId(), plate, model);
    return CarWrapper(v);
  }

  AppointmentWrapper BookAppointment(const CustomerWrapper& customer_obj, const CarWrapper& car_obj, int service_id, int time) {
    appointment* a = book_appointment(ptr_, customer_obj.GetId(), car_obj.GetId(), service_id, time);
    return AppointmentWrapper(a);
  }

  bool CompleteAppointment(int appointment_id) {
    return complete_appointment(ptr_, appointment_id);
  }

  std::vector<ServiceWrapper> GetAvailableServices() const {
    std::cout << "[Memory Track] Unmarshaling system available_services array to vector of wrappers..." << std::endl;
    std::vector<ServiceWrapper> results;
    results.reserve(ptr_->available_services.size());
    for (auto& s : ptr_->available_services) {
      results.emplace_back(&s);
    }
    return results;
  }

  std::vector<CustomerWrapper> GetCurrentCustomers() const {
    std::cout << "[Memory Track] Unmarshaling system current_customers array to vector of wrappers..." << std::endl;
    std::vector<CustomerWrapper> results;
    results.reserve(ptr_->current_customers.size());
    for (auto& c : ptr_->current_customers) {
      results.emplace_back(&c);
    }
    return results;
  }

  std::vector<AppointmentWrapper> GetAppointments() const {
    std::cout << "[Memory Track] Unmarshaling system appointments array to vector of wrappers..." << std::endl;
    std::vector<AppointmentWrapper> results;
    results.reserve(ptr_->appointments.size());
    for (auto& a : ptr_->appointments) {
      results.emplace_back(&a);
    }
    return results;
  }

  std::vector<CarWrapper> GetCurrentCars() const {
    std::cout << "[Memory Track] Unmarshaling underlying system current_cars array to a vector of wrapper entities..." << std::endl;
    std::vector<CarWrapper> results;
    results.reserve(ptr_->current_cars.size());
    for (auto& c : ptr_->current_cars) {
      results.emplace_back(&c);
    }
    return results;
  }

  void GetSystemStats(WasmBuffer<int>& out_buffer) const {
    if (out_buffer.GetElementCount() < 4) {
      std::cerr << "Error: output buffer must hold at least 4 dimensions." << std::endl;
      return;
    }
    out_buffer.data()[0] = ptr_->available_services.size();
    out_buffer.data()[1] = ptr_->current_customers.size();
    out_buffer.data()[2] = ptr_->current_cars.size();
    out_buffer.data()[3] = ptr_->appointments.size();
  }

 private:
  carWashSystem* ptr_;
};

std::string GetServiceDescriptionWrapper(serviceCategory category) {
  std::cout << "[Memory Track] Converting underlying c-string mapping to std::string..." << std::endl;
  const char* res = get_service_description_c_str(category);
  return std::string(res);
}

bool ValidatePromoCodeWrapper(const String& promo_code) {
  return validate_promo_code(promo_code.as<const std::string>().data());
}

// --- Memory Policy Educator ---
struct TicketMetadata {
  std::string note = "Initial Wash Comment";
};

class WashTicket {
 public:
  WashTicket(int val) : value(val) {
    std::cout << "[Policy Educator] [Heap/Static] WashTicket Default Constructor: this=" << this << std::endl;
  }
  WashTicket(const WashTicket& other) : value(other.value), metadata(other.metadata) {
    std::cout << "[Policy Educator] [Heap/Copy] WashTicket Copy Constructor (Stack to Heap Marshaling): copying from "
              << &other << " to new this=" << this << std::endl;
  }
  ~WashTicket() {
    std::cout << "[Policy Educator] [Destruction] WashTicket Destructor freeing memory at this=" << this << std::endl;
  }

  void setValue(int v) { value = v; }
  int getValue() const { return value; }

  TicketMetadata getMetadata() {
    std::cout << "[Policy Educator] [Heap/Reference] Surfacing underlying embedded TicketMetadata by reference at ptr=" << &metadata << std::endl;
    return metadata;
  }
  int value;
  TicketMetadata metadata;
};

static WashTicket globalTicket(100);

WashTicket GetTicketCopy() {
  std::cout << "[Policy Educator] Reading globalTicket at address: " << &globalTicket << " and forcing a return-by-value stack copy." << std::endl;
  return globalTicket;
}

WashTicket* GetTicketReference() {
  WashTicket* ticket_ptr = &globalTicket;
  std::cout << "[Policy Educator] Returning un-owned static2heap raw reference pointer: " << ticket_ptr << std::endl;
  return ticket_ptr;
}

std::unique_ptr<WashTicket> GetNewTicketOwnership() {
  std::unique_ptr<WashTicket> ticket = std::make_unique<WashTicket>(200);
  std::cout << "[Policy Educator] Allocating dynamic unique_ptr on persistent WASM heap at address: " << ticket.get() << std::endl;
  return ticket;
}

EMSCRIPTEN_BINDINGS(car_wash_tutorial) {
  enum_<serviceCategory>("ServiceCategory")
      .value("kExterior", serviceCategory::kExterior)
      .value("kInterior", serviceCategory::kInterior)
      .value("kFullDetail", serviceCategory::kFullDetail);

  enum_<appointmentStatus>("AppointmentStatus")
      .value("kScheduled", appointmentStatus::kScheduled)
      .value("kInProgress", appointmentStatus::kInProgress)
      .value("kCompleted", appointmentStatus::kCompleted)
      .value("kCancelled", appointmentStatus::kCancelled);

  class_<CustomerWrapper>("Customer")
      .constructor<>()
      .function("getId", &CustomerWrapper::GetId)
      .function("getName", &CustomerWrapper::GetName);

  class_<CarWrapper>("Car")
      .constructor<>()
      .function("getId", &CarWrapper::GetId)
      .function("getLicensePlate", &CarWrapper::GetLicensePlate)
      .function("getModel", &CarWrapper::GetModel)
      .function("getDimensions", &CarWrapper::GetDimensions)
      .class_function("createPremiumPackageCar", &CarWrapper::CreatePremiumPackageCar);


  class_<AppointmentWrapper>("Appointment")
      .constructor<>()
      .function("getId", &AppointmentWrapper::GetId)
      .function("getStatus", &AppointmentWrapper::GetStatus);

  class_<CarWashSystemWrapper>("CarWashSystem")
      .constructor<>()
      .function("registerCustomer", &CarWashSystemWrapper::RegisterCustomer)
      .function("registerCar", &CarWashSystemWrapper::RegisterCar)
      .function("bookAppointment", &CarWashSystemWrapper::BookAppointment)
      .function("completeAppointment", &CarWashSystemWrapper::CompleteAppointment)
      .function("getPricingMatrix", &CarWashSystemWrapper::GetPricingMatrix)
      .function("fillDailyRevenueList", &CarWashSystemWrapper::FillDailyRevenueList)
      .function("getCurrentCars", &CarWashSystemWrapper::GetCurrentCars)
      .function("getAvailableServices", &CarWashSystemWrapper::GetAvailableServices)
      .function("getCurrentCustomers", &CarWashSystemWrapper::GetCurrentCustomers)
      .function("getAppointments", &CarWashSystemWrapper::GetAppointments)
      .function("getSystemStats", &CarWashSystemWrapper::GetSystemStats);

  class_<ServiceWrapper>("Service")
      .constructor<>()
      .function("getId", &ServiceWrapper::GetId)
      .function("getName", &ServiceWrapper::GetName)
      .function("getPrice", &ServiceWrapper::GetPrice);

  register_vector<CarWrapper>("VectorCar");
  register_vector<ServiceWrapper>("VectorService");
  register_vector<CustomerWrapper>("VectorCustomer");
  register_vector<AppointmentWrapper>("VectorAppointment");

  class_<WasmBuffer<int>>("WasmBufferInt")
      .constructor<int>()
      .function("getView", &WasmBuffer<int>::GetView);

  function("getServiceDescription", &GetServiceDescriptionWrapper);
  function("validatePromoCode", &ValidatePromoCodeWrapper);

  class_<TicketMetadata>("TicketMetadata")
      .property("note", &TicketMetadata::note);

  class_<WashTicket>("WashTicket")
      .property("value", &WashTicket::value)
      .property("metadata", &WashTicket::metadata, emscripten::return_value_policy::reference());

  function("getTicketCopy", &GetTicketCopy);
  function("getTicketReference", &GetTicketReference, emscripten::return_value_policy::reference());
  function("getNewTicketOwnership", &GetNewTicketOwnership);

  emscripten::register_type<String>("string");
}
