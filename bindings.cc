#include <emscripten/bind.h>
#include <emscripten/val.h>

#include <cstring>
#include <string>
#include <vector>

#include "cpp_app/car_wash.h"

using namespace car_wash;

namespace car_wash
{

  // Decision 2: WasmBuffer for zero-copy and out parameters
  // This class allocates memory in the WASM heap and exposes it to JS.
  template <typename T>
  class WasmBuffer
  {
  private:
    // Note: Embind does not support binding more than one constructor with the
    // same argument count so we bind the factory function fromArray instead
    explicit WasmBuffer(const emscripten::val &array)
    {
      std::vector<T> cpp_array = emscripten::convertJSArrayToNumberVector<T>(array);
      bytes_.resize(cpp_array.size() * sizeof(T));
      if (cpp_array.size() > 0)
      {
        memcpy(bytes_.data(), cpp_array.data(), bytes_.size());
      }
    }

  public:
    // Creates a buffer with the given element count
    explicit WasmBuffer(int element_count = 0)
    {
      Resize(element_count);
    }

    // Creates a buffer by copying data from a (typed) array
    static WasmBuffer<T> FromArray(const emscripten::val &array)
    {
      return WasmBuffer<T>(array);
    }

    // Resizes the buffer to the given element count.
    // If element count is zero the memory is released.
    void Resize(int element_count)
    {
      if (element_count == 0)
      {
        std::vector<std::byte> empty;
        bytes_.swap(empty);
      }
      else
      {
        bytes_.resize(element_count * sizeof(T));
      }
    }

    // Returns the pointer to the data in the buffer
    uintptr_t GetPointer() { return reinterpret_cast<uintptr_t>(bytes_.data()); }

    // Returns the number of elements in the buffer
    int GetElementCount() { return bytes_.size() / sizeof(T); }

    // Returns a TypedArray view of the buffer.
    // Do not cache this value, bytes_.data() is invalidated on Resize
    emscripten::val GetView()
    {
      return emscripten::val(emscripten::typed_memory_view(
          bytes_.size() / sizeof(T), reinterpret_cast<const T *>(bytes_.data())));
    }

    void Zero()
    {
      if (!bytes_.empty())
      {
        memset(bytes_.data(), 0, bytes_.size());
      }
    }

  private:
    std::vector<std::byte> bytes_;
  };

  // Decision 1: Wrapped classes for complex structs
  // We wrap the C-style struct myCar to control how it is exposed to JS
  // and avoid costly serialization/deserialization overhead.
  class Car
  {
  public:
    Car(const std::string &plate, float dirt_level) : car_(new myCar())
    {
      car_->id = next_id_++;
      car_->dirt_level = dirt_level;
      std::strncpy(car_->plate, plate.c_str(), 9);
      car_->plate[9] = '\0';
    }
    ~Car() { delete car_; }

    int GetId() const { return car_->id; }
    void SetId(int id) { car_->id = id; }

    float GetDirtLevel() const { return car_->dirt_level; }
    void SetDirtLevel(float level) { car_->dirt_level = level; }

    // Decision 3 Scenario 2: Handling other unsupported types
    // Embind doesn't automatically convert fixed-size char arrays to JS strings.
    std::string GetPlate() const { return car_->plate; }
    void SetPlate(const std::string &plate)
    {
      std::strncpy(car_->plate, plate.c_str(), 9);
      car_->plate[9] = '\0';
    }

    myCar *get() { return car_; }

  private:
    myCar *car_;
    static inline int next_id_ = 1;
  };

  // Decision 3 Scenario 1: Handling struct type conversions
  void WashCarWrapper(Car &car) { wash_car(car.get()); }

  // Decision 3 Scenario 3: Handling Out Parameters
  void ComputeRequiredResourcesWrapper(Car &car, WasmBuffer<float> &resources_out)
  {
    compute_required_resources(car.get(), reinterpret_cast<float *>(resources_out.GetPointer()));
  }

  // Decision 2: Using WasmBuffer in a wrapper function
  void RunDiagnosticsWrapper(Car &car, WasmBuffer<int> &buffer)
  {
    run_diagnostics(car.get(), reinterpret_cast<int *>(buffer.GetPointer()), buffer.GetElementCount());
  }

  EMSCRIPTEN_BINDINGS(car_wash_lab)
  {
    emscripten::class_<Car>("Car")
        .constructor<std::string, float>()
        .property("id", &Car::GetId, &Car::SetId)
        .property("dirtLevel", &Car::GetDirtLevel, &Car::SetDirtLevel)
        .property("plate", &Car::GetPlate, &Car::SetPlate);

    // Expose the wrapper function instead of the raw C function
    emscripten::function("washCar", &WashCarWrapper);
    emscripten::function("computeRequiredResources", &ComputeRequiredResourcesWrapper);

    emscripten::class_<WasmBuffer<int>>("IntBuffer")
        .constructor<int>()
        .class_function("FromArray", &WasmBuffer<int>::FromArray)
        .function("getPointer", &WasmBuffer<int>::GetPointer)
        .function("getElementCount", &WasmBuffer<int>::GetElementCount)
        .function("getView", &WasmBuffer<int>::GetView);
    emscripten::class_<WasmBuffer<float>>("FloatBuffer")
        .constructor<int>()
        .class_function("FromArray", &WasmBuffer<float>::FromArray)
        .function("getPointer", &WasmBuffer<float>::GetPointer)
        .function("getElementCount", &WasmBuffer<float>::GetElementCount)
        .function("getView", &WasmBuffer<float>::GetView);

    emscripten::function("runDiagnostics", &RunDiagnosticsWrapper);
  }
} // namespace car_wash
