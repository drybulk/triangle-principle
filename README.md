# Triangle Principle · 다시

**추론의 단위를 세 노드 사이에서 세 번째 방향 연결이 생기는 사건으로 놓는다.** 어떤 연결이 생겼는지와 함께, 그 연결이 다른 활동에 읽힐 수 있었던 시점을 연구한다.

[핵심 원리](PRINCIPLE.md) · [G3 v1.0](g3.py) · [20회차 연구](studies/020/README.md) · [실험 데이터](data/README.md) · [체험판 코드](studio/)

## 직접 듣고 보기

[저장소 ZIP](https://github.com/drybulk/triangle-principle/archive/refs/heads/main.zip)을 풀고 studio 폴더의 index.html을 브라우저에서 열어 재생한다. 같은 폴더의 trace.js, trace53.js도 필요하다. 별도 서버나 계정은 필요 없다. 헤드폰을 사용하면 양쪽 활동을 구별하기 쉽다.

- **53번 곡**에서 22박동에 오른쪽만 cc→dd 생성을 한 번 건너뛴다. 23박동에는 저장된 변이 같아진다. ‘다른 활동만 듣기’를 켜고 28박동까지 들어 본다.
- **48번 곡**에서 22박동에 오른쪽만 A→B 재활성화를 한 번 건너뛴다. 25박동부터 달라지는 저장 변을 보고 40박동에서 다시 비교한다.

들리는 소리는 기록한 활동을 음향으로 표현한 것이다. 외부 악보는 중앙, 원본은 왼쪽, 한 번 생략한 사본은 오른쪽에 놓았다. 화면에는 선택한 경로를 표시한다. 전체 연결과 활동은 매 박동의 기록에서 확인할 수 있다. 체험판은 실제 실행 기록을 재생하며 임의로 새로운 입력을 주는 실시간 엔진은 아니다.

## 재현 환경

Python 3.10 이상, 표준 라이브러리만 사용한다. 저장소 루트에서 실행한다. Windows에서는 python 대신 py를 사용할 수 있다.

```sh
python -m unittest discover -s tests
python studies/020/bridge.py
python studies/020/report.py
python studio/build_trace.py
python studio/pack.py
```

마지막 명령은 다른 파일 없이 열 수 있는 Triangle-Studio.html을 만든다. [실험 전체를 다시 실행하는 방법](studies/020/README.md#재현)은 연구 기록에 정리했다. 원본 악보 조회를 제외한 실험과 체험은 인터넷 없이 동작한다.

## 이 저장소의 구성

| 경로 | 역할 |
|---|---|
| g3.py | 저장 집합과 활동 집합으로 한 박동을 계산하는 기준 구현 |
| score.py, data/ | 바흐 코랄 60곡의 관측과 내부 갱신 사이의 시간 배치 |
| studies/020/ | 출발점별 개입, 실제 진행 중 한 번의 읽기 생략, 표와 사례 검산 |
| studio/ | 48번과 53번의 실행 기록 생성기, 시각·청각 비교와 단일 파일 제작 |
| tests/ | 기준 구현과 비트 집합 구현의 일치, 두 곡의 개입 재현 |

[첫 기준 버전](https://github.com/drybulk/triangle-principle/commit/f72a8945e0988c9678c0b74e49314c58a4b5d0f6)은 16~19회차에서 사용한 G3의 갱신 원리를 집합 연산으로 정리했다. 이 저장소에서는 기준 엔진과 세계, 관찰자의 개입을 분리해 기록한다.
