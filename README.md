## 1. Design and Implementation

이번 과제에서는 저번에 Inheritance를 활용하여 작성한 Shape 과제에서 `Shape*`를 return 값으로 가지는 `clone()` function을 추가하였다.

Canvas라는 class를 구현하는 데 있어 가장 중요하게 생각했던 부분은 내부의 member variable이 Associative Container인 `unordered_map`이라는 점이었다.

```cpp
unordered_map<string, vector<Shape *>> layers;
```

각 Key에 대응하는 Value의 type을 `vector<Shape *>`로 설정하여 하나의 레이어에 여러 도형을 저장할 수 있도록 한 것이 특징이다. 그리고 vector 내부의 원소가 pointer라는 점에서 `->` 연산자를 적극적으로 활용해야겠다고 생각하였다. 예를 들어 `auto` type을 사용하여 vector 내부의 각 원소에 쉽게 접근하고, `->` 연산자를 이용하여 pointer가 가리키는 객체의 member function을 호출하는 방식이다.

이러한 구조를 생각해 보니 왜 Shape와 그 자식 class들의 `calcArea()`, `displayInfo()`, `clone()`과 같은 member function을 Virtual Function으로 정의하는지도 이해할 수 있었다. 만약 Virtual Function이 아니었다면 pointer의 type인 `Shape*`를 기준으로 호출할 함수가 결정되었을 것이다. 그러나 Virtual Function을 사용함으로써 Late Binding을 통해 실제 pointer가 가리키는 객체의 class에 따라 해당 member function을 호출할 수 있다.

Canvas를 구현하는 과정에서 반복문에는 공통적으로 `auto &p`를 사용하였는데, 이는 불필요한 객체의 복사를 최소화하기 위함이다. 또한 `const`가 붙은 member function에서는 `const auto &`를 사용하여 순회하는 과정에서 컨테이너의 원소를 변경하지 않도록 하였다.

### 1. Default Constructor

기본 생성자는 내부 구현을 따로 진행할 필요가 없다고 생각하였다. `unordered_map`은 STL에 정의된 Template Class로 자체적으로 Default Constructor를 가지고 있어 스스로 member variable을 초기화할 수 있기 때문이다.

Canvas의 member variable은 `layers` 하나뿐이고, 객체가 생성될 때 비어 있는 `unordered_map`으로 자동 초기화되므로 생성자의 내부를 비워 두었다.

### 2. Destructor

`unordered_map`과 `vector`는 자체적으로 Destructor를 가지고 있어 컨테이너가 사용하던 메모리는 자동으로 해제된다. 그러나 문제는 vector 내부의 pointer가 가리키는 동적 할당 객체에 대해서는 자동으로 `delete`가 이루어지지 않는다는 점이다.

따라서 `auto` type과 이중 for문을 활용하였다. 바깥쪽 for문에서는 각각의 pair를 나타내는 `p`를 받고, 안쪽 for문에서는 `p.second`를 이용하여 각 pair에 포함된 vector의 원소인 `q`에 접근하도록 하였다.

중요한 점은 이렇게 얻은 `q`의 type이 vector 내부의 원소 type인 `Shape*`와 같으므로 `delete q`를 통해 해당 객체의 메모리를 해제할 수 있다는 것이다.

또한 Shape의 Destructor가 Virtual Destructor로 선언되어 있기 때문에 `Shape*`를 통해 객체를 삭제하더라도 자식 class의 Destructor가 먼저 호출되고 이후 부모 class의 Destructor가 호출된다.

### 3. Copy Constructor

Copy Constructor에서는 `unordered_map`과 `vector`의 Container로서의 특성을 활용하였다. `unordered_map`에서는 `[key]`를 통해 해당 Value에 접근할 수 있다는 점과 vector에서는 `push_back()`을 활용하여 뒤에 원소를 추가할 수 있다는 점을 이용하였다.

바깥쪽 for문에서는 `other.layers`에 대해 각각의 pair를 받았고, 안쪽 for문에서는 pair의 `second`, 즉 vector의 각 원소에 접근하였다.

가장 중요하게 생각한 부분은 각각의 원소인 pointer를 그대로 복사하여 Shallow Copy가 발생하지 않도록 하는 것이었다. Shallow Copy가 발생하면 서로 다른 Canvas 객체가 같은 도형 객체를 가리키기 때문에 내부의 값이 예상치 못하게 변경되거나 동일한 메모리를 중복으로 해제할 위험이 있다.

따라서 Deep Copy를 보장하기 위해 앞서 정의한 `clone()` function을 활용하였다. `clone()`은 `new`와 Copy Constructor를 활용하여 Heap에 새로운 객체를 생성하고 그 주소를 반환한다.

```cpp
layers[p.first].push_back(q->clone());
```

이를 통해 기존 객체와 동일한 값을 가지면서도 서로 다른 메모리 공간에 존재하는 객체를 생성할 수 있었으며, vector 내부의 원소 순서도 유지할 수 있었다.

### 4. Assignment Operator Overloading

Assignment Operator를 구현할 때는 가장 먼저 해당 operator를 호출하는 객체 내부에 기존에 저장되어 있던 객체들을 모두 삭제해야 한다고 생각하였다.

그러나 같은 두 객체를 대입하는 경우, 즉 값이 같은 것이 아니라 저장된 주소가 같은 경우에는 호출 객체의 내부 값을 삭제하는 과정에서 대입하려고 하는 원본 객체의 값도 함께 삭제된다는 문제가 발생한다.

따라서 다음과 같은 코드를 활용하여 Self-assignment를 방지하였다.

```cpp
if (this == &other) {
    return *this;
}
```

Self-assignment가 아닌 경우에는 Destructor에서 사용한 방식과 동일하게 기존 도형 객체들을 삭제하고 `layers.clear()`를 통해 기존 레이어를 제거하였다. 그 이후에는 Copy Constructor에서 사용한 방식과 동일하게 `clone()`을 활용하여 Deep Copy를 진행하였다.

또한 `a = b = c`와 같은 연속적인 대입 연산이 가능해야 하므로 Reference를 return하도록 하였다. Return type이 `Canvas&`이기 때문에 `return *this;`를 통해 현재 객체를 복사하지 않고 Reference 형태로 반환할 수 있도록 하였다.

### 5. addShapeToLayer()

이는 `unordered_map`의 각 Key에 대응하는 vector에 Shape pointer를 추가하는 연산이다.

`map[key]` 형태는 Key가 존재하면 해당 Value에 접근하고, 존재하지 않으면 새로운 Key와 Value를 생성하기 때문에 이번 함수에서 원하는 기능이라고 볼 수 있다.

따라서 이러한 기능과 vector의 `push_back()` member function을 활용하여 구현하였다. 이 과정에서 도형이 추가된 순서도 유지할 수 있었다.

### 6. removeLayer()

만약 Key가 존재하지 않는다면 `false`를 return해야 하므로 `unordered_map`의 member function인 `find()`를 사용하였다.

직접 모든 원소를 확인하면 O(N)의 시간 복잡도를 가지지만, `unordered_map`의 `find()`는 평균 O(1)의 시간 복잡도를 가지기 때문에 이를 사용하는 것이 효율적이라고 판단하였다.

`find()`는 해당 Key를 찾지 못한 경우 `end()`에 해당하는 iterator를 반환하므로 다음과 같은 방식으로 검사하였다.

```cpp
if (layers.find(layerName) == layers.end()) {
    return false;
}
```

해당 Key가 존재한다면 vector 내에 저장된 각 pointer에 대해 `delete`를 수행하고, 이후 `erase()` member function을 활용하여 해당 레이어를 제거하였다. 마지막으로 삭제가 정상적으로 이루어졌음을 의미하는 `true`를 반환하였다.

### 7. calcLayerArea() & calcTotalCanvasArea()

`calcLayerArea()`에서는 앞에서 설명한 `find()`의 성질을 활용하여 해당 레이어가 존재하지 않는 경우 `0.0`을 return하도록 하였다.

그리고 함수 내부에 `sum`이라는 Local Variable을 선언하고, `auto`를 사용하여 각각의 vector 원소에 접근한 상황에서 `->` 연산자를 활용해 Shape 또는 Shape의 자식 class에 구현된 `calcArea()` member function을 호출하도록 하였다.

이 과정에서 `layers.at(layerName)`을 사용한 이유는 해당 Key에 대응하는 Value인 vector를 가져오기 위함이다. 처음에는 `[]` operator를 사용하려고 하였으나, 해당 operator는 새로운 원소를 생성할 수 있기 때문에 `const` member function에서는 사용할 수 없었다. 따라서 `at()` member function을 활용하였고, 각 도형의 넓이를 `sum`에 더해 준 뒤 반환하였다.

`calcTotalCanvasArea()`에서는 `auto`를 통해 각 pair의 `first`에 해당하는 레이어 이름을 가져오고, for문을 활용하여 각각의 레이어 이름을 `calcLayerArea()`에 전달하였다. 이미 각 레이어의 넓이를 계산하는 함수를 구현하였기 때문에 동일한 기능을 다시 구현하기보다는 기존 함수를 활용하는 것이 좋다고 생각하였다.

### 8. printCanvasStructure()

각 pair의 `first`에 해당하는 레이어 이름을 먼저 출력한 뒤, 각각의 Shape와 Shape의 자식 class에서 구현한 Virtual Function인 `displayInfo()`를 pointer와 `->` 연산자를 통해 호출하였다.

`displayInfo()`를 Virtual Function으로 정의하였기 때문에 vector에 저장된 pointer의 type이 `Shape*`이더라도 Late Binding을 통해 실제로 가리키는 자식 class의 member function을 호출할 수 있었다. 따라서 도형의 종류를 별도로 구분하거나 출력 방식을 다시 구현할 필요가 없었다.

또한 `unordered_map`의 특성으로 인해 레이어 사이의 출력 순서는 보장되지 않지만, 각 레이어 내부의 도형은 vector에 저장되어 있기 때문에 추가된 순서대로 출력된다.

---

## 2. Test Strategy and Results

### 1. Provided Test Case

먼저 교수님이 제공하신 `main.cpp`를 활용하여 레이어의 추가 및 삭제, 각 레이어와 전체 Canvas의 넓이 계산, 도형의 정보 출력 등을 확인하였다.

전체 Canvas의 넓이는 117.841이었으며, Garbage 레이어를 삭제한 이후에는 93.2743으로 감소하였다. 모든 계산 결과가 Expected Result와 일치하였고, 각 도형의 Destructor도 정상적으로 호출되었다.

### 2. Additional Test Cases

기존 Test Case에서는 Canvas의 기본적인 기능들은 검증할 수 있었지만, Copy Constructor와 Assignment Operator에 대한 검증이 이루어지지 않았다고 판단하였다. 특히 이번 과제에서는 pointer를 통해 도형을 관리하기 때문에 Deep Copy가 정상적으로 이루어지는지를 중점적으로 확인하고자 하였다.

**(1) Copy Constructor**

Canvas 객체 `c1`을 생성하고 하나의 레이어에 넓이가 각각 20과 12인 Rectangle과 Triangle 객체를 추가하였다. 이후 Copy Constructor를 통해 생성한 `c2`의 전체 넓이가 기존 객체와 동일한 32.0인지 확인하였다.

**(2) Assignment Operator**

Assignment Operator의 경우 비어 있는 객체에 대입하는 것보다는 이미 도형이 저장되어 있는 객체에 대입하는 것이 좋다고 생각하였다. 따라서 `c3`에 Old라는 레이어를 미리 추가하고 `c1`을 대입하였다. 이를 통해 기존 레이어가 정상적으로 제거되고 새로운 값들이 제대로 복사되는지 확인하였다.

**(3) Self-assignment**

Assignment Operator를 구현하는 과정에서 Self-assignment를 방지하는 조건을 추가하였다. 따라서 `c3 = c3`를 실행한 이후에도 기존 넓이인 32.0이 유지되는지를 확인하였다.

**(4) Deep Copy**

단순히 복사된 객체의 값이 기존 객체와 동일하다고 해서 Deep Copy가 이루어졌다고 판단할 수는 없다. 따라서 원본 객체인 `c1`의 Test 레이어를 삭제한 이후에도 복사된 객체인 `c2`와 `c3`의 넓이가 그대로 유지되는지를 확인하였다.

**(5) Removal of a Non-existing Layer**

기존 Test Case에서는 존재하는 레이어를 삭제하는 경우만 확인하였기 때문에, 존재하지 않는 레이어에 대해 `removeLayer()`를 호출하였을 때 `false`가 return되는지도 확인하였다.

### 3. Test Results

Additional Test Case에서는 `assert()`를 활용하여 실제 결과가 Expected Result와 일치하는지를 확인하였다.

| Test Case | Expected Result | Actual Result | Status |
| --- | --- | --- | --- |
| Copy Constructor | 32.0 | 32.0 | PASS |
| Assignment Operator | 32.0 | 32.0 | PASS |
| Old Layer after Assignment | 0.0 | 0.0 | PASS |
| Self-assignment | 32.0 | 32.0 | PASS |
| Original Canvas after Removal | 0.0 | 0.0 | PASS |
| Copied Canvas after Removal | 32.0 | 32.0 | PASS |
| Assigned Canvas after Removal | 32.0 | 32.0 | PASS |
| Non-existing Layer Removal | false | false | PASS |

모든 `assert()` 조건을 만족하였으며, `Add tests passed.`가 정상적으로 출력되었다. 특히 원본 객체의 레이어를 삭제한 이후에도 복사된 객체의 값이 유지되는 것을 통해 Deep Copy가 정상적으로 이루어졌음을 확인할 수 있었다.

또한 Additional Test Case에서 생성한 Canvas 객체들은 Local Variable로 선언하였기 때문에 Scope를 벗어날 때 Destructor가 자동으로 호출되었으며, 내부에 저장된 도형들도 정상적으로 삭제되는 것을 확인하였다.
