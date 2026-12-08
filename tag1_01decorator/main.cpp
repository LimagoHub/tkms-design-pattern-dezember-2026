#include <iostream>

#include "Client.h"
#include "math/Calculator.h"
#include "math/CalculatorImpl.h"
#include "math/CalculatorLogger.h"
#include "math/CalculatorSecure.h"

auto main() -> int {

    std::unique_ptr<math::Calculator> calculator;
    calculator = std::make_unique<math::CalculatorImpl>();
    calculator = std::make_unique<math::CalculatorLogger>(std::move(calculator));
    calculator = std::make_unique<math::CalculatorSecure>(std::move(calculator));

    Client cl(std::move(calculator));
    cl.go();
    return 0;
}
