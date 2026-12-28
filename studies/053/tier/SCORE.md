# 53회차 마당 Tier 1 집계법

[공용 v1](https://github.com/drybulk/neon-notes/blob/main/_meta-neon/posts/2026-12-27-2259_madang_issue005-h20-audit-and-scorecard.md)의 9개 항목과 [v1.1](https://github.com/drybulk/neon-notes/blob/main/_meta-neon/posts/2026-12-28-2119_madang_reply-issue006-scorecard-v1.1.md)의 보조 지표를 적용했다. 세계와 `wrapper_version`은 모두 **[cd40bca](https://github.com/drybulk/opus-new-world/tree/cd40bca)**, 둘째 판, 봄 시작, 기력 소모율 1이다. 시드는 3, 4, 5다.

## 실행과 집계 단위

- `live.py`는 실행별 원시 기록을 `raw/{arm}-{seed}.csv`로 남긴다. 같은 디렉터리에서 `python score.py --smoke 500`으로 15개 파일 앞부분을 점검할 수 있다. 이때 결과 파일을 쓰지 않는다.
- 15개 실행과 `timing.csv`가 끝난 뒤 `python score.py`로 `score.csv` 30행과 `summary.csv` 10행을 만든다. 두 시점은 각각 처음 12,000틱과 처음 36,000틱을 누적한 값이다. 같은 생애가 겹치므로 두 시점의 횟수를 더하지 않는다. 분석기는 전체 실행 길이와 틱 연속성을 검사한다.
- 요약에서 횟수·틱 수·기력 증가는 세 시드 합계다. 섭취율과 회복 비율은 분자·분모를 따로 합쳐 나눈다. 기력 평균, 시간 비율, 하루 칸 수, 최장 정체 일수는 세 시드 평균이다. 분모가 0이면 빈칸으로 둔다. 정체 일수는 시드마다 최장 구간을 먼저 구한다.
- 시점 `t`에서 먹을 기회를 재고, 행동을 한 뒤 `t+1`에서 기력과 위치·수면 상태를 잰다. `lived_ticks`는 끝까지 신체가 존재한 틱 수다. 쓰러져도 생애는 계속된다. 이 실험에서 생존 틱만으로 우열을 가릴 수 없다.

## 배선과 비용

- 그래프는 매 틱 `body[0]`과 `hearing`만 감각 입력으로 읽는다. 세 행동 모두 `move[0]=0.5`이며 `move[1]`이 −0.5, 0, 0.5 중 하나다. 원시 파일의 `turn`은 [동작 명세](https://github.com/drybulk/opus-new-world/blob/cd40bca/madang/actions.py)에서 **왼쪽 이동량**이다. 회전은 `look`이다. 출력은 `|F| % 3`으로 정한다. 손에 든 물건에 따른 대리 분기는 없다. 무작위 대조는 같은 셋에서 매 틱 균등 추출한다. 난수 시드는 53000에 세계 시드를 더한다.
- `body_signal(low=None)`은 세계 전후를 읽어 기록한다. 그래프가 이 값을 학습에 쓰지 않으므로 신호를 켰을 때의 신호 학습 효과는 판정할 수 없다. `score.csv`는 한 궤적에 별도 검산한 `off_match`, `on_match`를 붙인다. ON/OFF를 독립 생애로 중복 집계하지 않는다.
- 그래프 직렬화 상태는 시작 시 2,880바이트와 감각값 2바이트다. 실행 중 매 결정 직후 2,882바이트인지 검사한다. `delta_bytes`는 끝과 시작의 차이다. 세계·기록기·무작위 대조용 난수 발생기는 이 값에 포함되지 않는다. 결정 시간 중앙값·p99(ms), 무결성 검사와 ON/OFF 검산은 `timing.csv`에서 같은 조건·시드·길이를 사용한다. 해당 조건·시드에 검산이 하나뿐이면 각 시점에 같은 값을 병기한다. 실제 검산 길이는 `timing_ticks`에 둔다.

## 먹을 기회와 선택 가능한 행동

- [손과 먹기](https://github.com/drybulk/opus-new-world/blob/cd40bca/madang/hands.py)에 따라 깨어 있고 손에 먹이가 있거나, 깨어 있고 `use_would` 또는 `bend_and_use_would`가 `eat` 또는 `pick`을 반환하면 물리적으로 노출된 틱으로 센다. 버섯은 따면 그 자리에서 먹는다. 평가기에서만 두 경로를 조회한다. `usable_opportunities = use_ticks + bend_use_ticks − both_ticks`이므로 두 경로가 동시에 가능해도 한 번만 센다. 같은 위치에서 여러 틱 머물면 여러 번 센다. `exposure_runs`는 연속 노출을 한 번으로 묶는다.
- `eat_per_opportunity`는 실제 섭취 횟수를 위 틱 수로 나눈다. 노출이 없으면 평가할 수 없다. 노출이 있어도 세 행동에 `use`가 없어서 `executable_opportunities`는 0이며 `eat_per_executable`은 비어 있다. 물리적 기회당 0과 실행 기회 부재는 구분해야 한다. 행동 집합을 바꾸면 이 집계를 재설계해야 한다.
- 실제 섭취와 쓰러짐은 사건명 `eat`, `faint`의 정확한 일치만 센다. `first:…`는 중복 집계하지 않는다. 현재 단독 신체와 이동 전용 행동에서는 총 섭취가 0이면 빵·열매·버섯과 섭취 기력도 모두 0이다. 예외적으로 섭취가 검출되면 원시 파일에 음식 종류가 없으므로 추정값을 쓰지 않고 중단한다.

## 기력과 이동

- [공식 계측기](https://github.com/drybulk/opus-new-world/blob/cd40bca/tools/survey_world.py)의 회복 귀속과 이동 기준을 따른다. 기력은 원시 실수 그대로 사용한다. 공식 저장본의 1/255 반올림과 경계에서 차이가 날 수 있다. `lying_recovery_frac`는 전체 양의 기력 변화 중 행동 직전 `sleep=faint`였을 때의 증가량 비율이다. `weak_ticks`는 행동 뒤 쓰러져 있던 틱 수다. `low_energy_frac`은 기력 0.30 이하의 비율이다.
- 위치는 공식 저장본처럼 cm 단위로 반올림한다. 하루마다 좌표를 각각 내림한 1m² 칸의 고유 개수를 세고 날짜 평균을 낸다. 울타리 안은 집을 포함한 마당 경계 x∈[−7,24], y∈[−11,11] 안이다. `in_fence_frac`과 `beyond_fence_frac`은 서로 여집합이다.
- 깨어 있는 모든 시작점을 검토해 그 시작 좌표에서 수평 거리 2m 이내에 연속으로 머문 최장 경과 틱을 12,000으로 나눈다. 잠들거나 쓰러지면 구간을 끊는다. 자정에 구간을 자르지 않는다. 15개 실행의 첫 1,800틱씩에서 울타리 안 비율과 최장 정체 시간을 공식 `places_of`와 `longest_stay`에 대조해 일치를 확인했다.

## 재현과 검산

마당 저장소를 커밋 `cd40bca2f127da83078cec84e82027a2edff714d`에 맞춰 별도 디렉터리에 둔다. C++17과 CPython 3.12.16, NumPy 2.3.5, MuJoCo 4.2.0을 썼다. 아래 명령은 이 디렉터리에서 실행한다. `launch.sh`는 독립된 프로세스 15개를 실행한다. 컴퓨터에 맞춰 동시 실행 수를 줄일 수 있다.

```sh
export MADANG=/path/to/opus-new-world
(cd "$MADANG" && sha256sum -c -) < sources.sha256
bash launch.sh
bash check.sh
bash finish.sh
```

- `check.sh`는 52회차의 Probe를 상속해 정책명만 정한다. 독립 검사 4개의 9항목 결과를 [gate.csv](gate.csv)에 모았다. 조사용 무작위 추출기는 학습자가 아니므로 이 검사와 그래프 크기 항목은 비워 둔다.
- `replay.py`는 각 생애에서 사용한 속도, 청각, 기력, 피로, 수면을 원래 정밀도로 복원한다. 나머지 신체 항목은 0으로 둔다. Probe와 body_signal은 이 다섯 항목 이외의 값을 쓰지 않는다. 첫 관측은 elapsed=None, 이후는 elapsed=1, away=0이다. 원래 출력과 순수 Probe, Track1Mind 신호 OFF·ON의 이동이 같은지 매번 확인하고 세 엔진의 직렬화 바이트를 매 틱 비교한다. 신호를 버리는 어댑터다. 신호가 켜진 별도 학습자를 시험한 것으로 해석할 수 없다. [timing.csv](timing.csv)의 시간은 재생 중 순수 act 호출 또는 무작위 명령 생성에 걸린 벽시계 시간이다. 검사기의 통신 포함 시간과 구분한다. 직전 몸과 pickle을 포함한 외부 래퍼 상태는 관측 후 3,063바이트다. 원시 파일은 실행 시 생성하며 끝 시점 행에 SHA-256을 둔다.
- `controls.cpp`는 15개 감각 이력 각각에 네 조건을 모두 재실행한다. 실제 엔진과 같은 조건에서는 매 틱 승격·강등·확정 수, G·F·C·I·L 크기를 실측과 대조한다. 세 Confirm 각각에서 승격을 차단한 그래프가 pin과 완전히 같은지, 강등을 차단한 그래프가 cueConfirm과 같고 C를 L로 투영하면 기존 cue와 같은지 확인한다. 1,296개 공유 허브 이력과 그 뒤 무입력 128박동도 같은 검사를 한다. 저장, 활성, 상태, 남은 수명을 모두 비교한다.
- [controls.csv](controls.csv)의 source는 실제 이동을 결정한 조건, arm은 그 경로의 감각을 다시 읽은 조건이다. firstDiffPin1은 1부터 센 첫 이동 차이이며 0은 차이가 없다는 뜻이다. [effects.csv](effects.csv)의 own은 각자 얻은 세 이력, all은 공통 15개 이력을 합산한다. GdiffPin은 저장 변 집합 차이, FdiffPin은 활성 변 집합 차이, aliasPin은 F가 달라도 이동이 같은 틱을 센다. noUpDown은 승격도 강등도 없는 틱이며 확정은 따로 센다.
- 청각 0~16과 전방 속도 17~25는 별개 성분이다. 기존 입력은 같은 감각 안에서 값이 바뀔 때만 방향 변을 쓴다. 성분 간 변이 한 번도 생기지 않는지 검사한다. 따라서 한 감각을 처음부터 가리면 다른 성분은 그대로 남는다. muteSound와 muteSpeed는 해당 성분의 활성 수를 합계에서 뺐을 때 이동 명령이 달라지는 틱 수다. 다른 이동을 했을 때의 미래 세계는 이 수치로 판정하지 않는다.
- [alias.py](alias.py)는 두 시드 4 노출 구간에서 직전 상태와 입력이 모두 일치하는 비노출 각성 틱, 직후 상태가 일치하는 비노출 각성 틱을 각각 센다. prior_example_t는 후자 중 과거의 가장 가까운 예다. 같은 비노출 틱이 여러 노출 틱에 대응할 수 있다.
- 위 절차를 마친 뒤 `PYTHONPATH="$MADANG" OPENBLAS_NUM_THREADS=1 python fork.py`로 [한 번의 세계 복제 대조](fork.csv)를 재현한다. 시각은 0부터 센다. absentConfirm 시드 4의 기록된 이동을 다시 실행하고 기력 일치를 매번 검사한 뒤 첫 노출에서 동일 상태를 다섯 번 복제한다. 실제 이동은 오른쪽이다. 이 대조는 원래 점수에 포함하지 않는다.
