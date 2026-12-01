# Software 3D Renderer (C)

GPU나 그래픽스 API(OpenGL, DirectX) 없이 **CPU만으로 3D 그래픽스 파이프라인을 직접 구현**한 소프트웨어 렌더러입니다.
SDL2는 완성된 픽셀 버퍼를 화면에 띄우는 데만 사용합니다.

Pikuma의 *3D Computer Graphics Programming* 강의를 따라가며 구현했습니다.

![렌더링 결과](media/render.gif)

## 구현한 것

| 단계 | 내용 |
|---|---|
| 기하 변환 | 벡터·4×4 행렬 연산, 월드·뷰 변환, 원근 투영 행렬 |
| 컬링 | 백페이스 컬링 (법선과 카메라 방향의 내적) |
| 래스터화 | 삼각형을 flat-top / flat-bottom으로 나눠 스캔라인으로 채우기 |
| 셰이딩 | 방향광 기반 flat shading |
| 텍스처 | UV 매핑, 1/w 보간을 이용한 원근 보정 텍스처 매핑 |
| 깊이 처리 | 페인터 알고리즘(퀵소트) → 픽셀 단위 Z-buffer |
| 에셋 | OBJ 파서(정점·UV·면), PNG 텍스처 로드 ([upng](https://github.com/elanthis/upng)) |
| 기타 | 동적 배열 직접 구현, 고정 타임스텝 렌더 루프 |

## 구조

```
Pikuma3D/
  Main.c        렌더 루프: 입력 → 변환·투영 → 래스터화
  vector.c      벡터 연산
  matrix.c      변환·투영 행렬
  triangle.c    삼각형 래스터화, 텍스처 샘플링, Z-buffer
  mesh.c        OBJ 로드
  texture.c     UV, PNG 텍스처
  light.c       flat shading
  display.c     SDL 창, 컬러 버퍼
  array.c       동적 배열
```

## 실행

Visual Studio에서 `Pikuma3D.sln`을 열고 빌드합니다. SDL2가 필요합니다.

| 키 | 동작 |
|---|---|
| 1 / 2 | 와이어프레임 + 정점 / 와이어프레임 |
| 3 / 4 | 채운 삼각형 / 채운 삼각형 + 와이어프레임 |
| 5 / 6 | 텍스처 / 텍스처 + 와이어프레임 |
| C / D | 백페이스 컬링 켜기 / 끄기 |
