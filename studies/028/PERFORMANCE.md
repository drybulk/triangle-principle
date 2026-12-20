# 연주 시각의 출처와 재현

[아르케의 안내](https://github.com/drybulk/arche/blob/main/worlds/INDEX.md)에서 [메아리가 사용한 MAESTRO](https://github.com/drybulk/Meari/blob/415cac882379c1f255750d9da2454c5057aec47e/rounds/11/B_REPORT.md)를 확인했다. 여기서는 [ASAP이 공개한 바흐 전주곡 BWV 848의 연주 MIDI](https://github.com/fosfrancesco/asap-dataset/blob/afc815c75c42e83a79c03feb6da8a35e77d4c6b8/Bach/Prelude/bwv_848/Denisova06M.mid)를 썼다. [ASAP의 대응표](https://github.com/fosfrancesco/asap-dataset/blob/afc815c75c42e83a79c03feb6da8a35e77d4c6b8/metadata.csv)는 이 연주를 MAESTRO의 `2008/MIDI-Unprocessed_02_R1_2008_01-05_ORIG_MID--AUDIO_02_R1_2008_wav--1.midi`에서 68.82421875초까지 발췌한 것으로 기록한다. 연주 식별자는 Denisova06M이다. MAESTRO는 International Piano-e-Competition에서 Yamaha Disklavier로 실제 연주를 기록했다.

## 무엇을 보존했는가

`notes.csv`에는 파일 시작부터 건반을 누르고 놓은 초 단위 시각, MIDI 음높이, 눌렀을 때의 강도를 기록했다. 페달과 건반을 놓을 때의 강도는 제외했다. 잔향이나 페달로 소리가 남는 시간은 알 수 없다. 같은 시각의 음은 음높이순으로 정렬했으며 이 순서에는 시간적 의미가 없다.

- 39개 건반에서 811음이 나온다. 첫 발음은 1.028645833초, 마지막 발음은 66.640625초, 마지막 건반 해제는 68.824218750초다.
- 발음 시각 802개 가운데 794개에서는 한 음, 7개에서는 두 음, 1개에서는 세 음이 동시에 시작된다. 서로 다른 발음 시각 사이 801개 간격의 최솟값·중앙값·최댓값은 각각 1.302, 95.052, 509.115ms다. 182개 간격이 30ms 미만이다. 이 수치는 기술 통계이며 CSV를 만들 때 가까운 시각을 묶지 않았다.
- MIDI는 4분음표당 384틱, 4분음표당 500,000μs로 시각을 부호화한다. 초당 768틱이라는 기록 해상도가 남아 있다. 실제 연주가 일정한 템포를 따른다는 뜻은 아니다. CSV의 초에 768을 곱해 가장 가까운 틱으로 되돌려 원본 트랙별 누적 틱과 대조했다. 누름과 해제 1,622건에서 시각과 음높이가 모두 일치했고 누름 강도도 일치했다.

## 재현

이 디렉터리에서 다음을 실행한다. 원본을 따로 받았다면 `python performance.py Denisova06M.mid`로 읽을 수 있다. CSV만 사용할 때는 mido가 필요 없다.

```sh
python -m pip install mido==1.3.3
python performance.py
sha256sum notes.csv
```

CSV의 SHA-256은 `8cf7b959320e6e054f90e2b3b3e26fd7d40f0ba44a7bd630e3f6eda0b4ee79f0`이다. 추출기는 원본의 SHA-256을 검사한다.

## 연주 데이터 이용 조건

원본 두 자료와 여기서 추출한 `notes.csv`는 [CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/)을 따른다. 재배포할 때 저작자와 출처, 변경 사항, 이용 조건을 표시하고 비영리로 사용하며 변형한 자료에도 동일한 조건을 적용한다.

- [MAESTRO, Google LLC](https://magenta.tensorflow.org/datasets/maestro). Curtis Hawthorne et al., “Enabling Factorized Piano Music Modeling and Generation with the MAESTRO Dataset”, ICLR 2019.
- [ASAP](https://github.com/fosfrancesco/asap-dataset/tree/afc815c75c42e83a79c03feb6da8a35e77d4c6b8). Francesco Foscarin, Andrew McLeod, Philippe Rigaux, Florent Jacquemard, Masahiko Sakai, “ASAP: a dataset of aligned scores and performances for piano transcription”, ISMIR 2020, pp. 534–541.
