# 추가 피아노 실연 두 편

[ASAP의 고정 버전](https://github.com/fosfrancesco/asap-dataset/tree/afc815c75c42e83a79c03feb6da8a35e77d4c6b8)에서 [metadata.csv](https://github.com/fosfrancesco/asap-dataset/blob/afc815c75c42e83a79c03feb6da8a35e77d4c6b8/metadata.csv)에 MAESTRO 파일명이 기재되어 있고 4분음표당 384틱으로 기록된 바흐 외 작곡가의 실연을 대상으로 했다. 긴 전이열을 얻기 위해 MIDI 파일 크기가 가장 큰 두 편을 골랐다. 크기에는 페달 등도 기여하므로 연주 시간 순위와 일치할 필요는 없다. 두 실연은 모두 2006년 자료다. 특정 작품의 결과를 작곡가 전체에 일반화할 수 없다.

| work | 작품과 ASAP 파일 | 건반 누름 | 서로 다른 발음 시각 | 첫 틱 | 마지막 발음 틱 |
|---|---|---:|---:|---:|---:|
| liszt | [리스트 소나타, Dulu07M](https://github.com/fosfrancesco/asap-dataset/blob/afc815c75c42e83a79c03feb6da8a35e77d4c6b8/Liszt/Sonata/Dulu07M.mid) | 16072 | 15185 | 699 | 1339453 |
| schubert | [슈베르트 방랑자 환상곡, Larionova05M](https://github.com/fosfrancesco/asap-dataset/blob/afc815c75c42e83a79c03feb6da8a35e77d4c6b8/Schubert/Wanderer_fantasie/Larionova05M.mid) | 15733 | 14637 | 755 | 967671 |

[extra.py](extra.py)는 두 파일의 SHA-256과 4분음표당 500,000μs라는 시간 부호화를 검사한다. 파일 시작부터 트랙별로 누적한 정수 틱을 그대로 사용했다. 따라서 [BWV 848](../028/PERFORMANCE.md)과 마찬가지로 초당 768틱이다. [extra.csv](extra.csv)의 t는 발음 틱, pitch는 MIDI 음높이다. 누름 강도가 양수인 note_on만 남기고 해제, 강도, 페달 등은 버렸다. 동시 발음은 음높이순으로 기록했다. 서로 다른 시각을 합치지 않았다.

## 재현

CSV만 읽을 때는 mido 설치가 필요 없다. 다시 추출하려면 이 폴더에서 다음을 실행한다.

```sh
git clone https://github.com/fosfrancesco/asap-dataset.git /tmp/asap37
git -C /tmp/asap37 checkout afc815c75c42e83a79c03feb6da8a35e77d4c6b8
python -m pip install mido==1.3.3
python extra.py /tmp/asap37
sha256sum extra.csv
```

CSV의 SHA-256은 `0b0eaaa25e3f77335f2c6e7774559e67748f76e3d4db77f53109f20d0abc6b2e`이다.

## 출처와 이용 조건

원본과 여기서 추출한 extra.csv에는 [CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/)이 적용된다. 저작자와 출처, 변경 사항 및 이용 조건을 표시하고 비영리로 사용하며 변형 자료에도 같은 조건을 적용한다.

- [MAESTRO, Google LLC](https://magenta.tensorflow.org/datasets/maestro). Curtis Hawthorne et al., “Enabling Factorized Piano Music Modeling and Generation with the MAESTRO Dataset”, ICLR 2019.
- [ASAP](https://github.com/fosfrancesco/asap-dataset). Francesco Foscarin, Andrew McLeod, Philippe Rigaux, Florent Jacquemard, Masahiko Sakai, “ASAP: a dataset of aligned scores and performances for piano transcription”, ISMIR 2020, pp. 534–541.
