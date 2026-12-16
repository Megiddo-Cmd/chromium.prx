# chromium.prx

PSP-3000 / Firmware 6.61 / ARK-5(cIPL)을 대상으로 하는 Chromium 포팅 연구용 PRX 시스템 플러그인입니다.

> 현재 단계는 **Phase 1 — PRX 기반 구축**입니다. 이 저장소는 실제 Chromium/Blink/V8 소스를 포함하지 않으며, PSP에서 검증 가능한 플러그인 생명주기·브라우저 상태·오버레이·프레임버퍼·입력·메모리 인터페이스를 먼저 구축합니다.

## 목표

- 기존 XMB 인터넷 브라우저 진입 방식과 UI를 보존
- 브라우저 활성 상태에서 동작하는 PRX 생명주기 구현
- 480×272 화면에 대한 네이티브 오버레이 기반 마련
- 이후 렌더링 엔진을 연결할 수 있는 surface/compositor 경계 정의
- PSP-3000 64MB 메모리와 일본어 표시를 고려한 단계적 포팅 연구

## 빌드 환경

공식 [PSPSDK](https://github.com/pspdev/pspsdk)와 PSPDEV 툴체인이 필요합니다. ARK-5는 최신 PSPSDK 개발 빌드와 [psp-cfw-sdk](https://github.com/pspdev/psp-cfw-sdk)를 요구합니다.

```sh
make
make install
```

`make install`은 다음 산출물을 만듭니다.

- `dist/chromium.prx`
- `dist/seplugins/chromium.prx`
- `dist/seplugins/vsh.txt`
- `dist/seplugins/vsh_ef0.txt`

메모리 스틱의 `seplugins`에 복사한 뒤 ARK-5 플러그인 관리에서 VSH 플러그인을 활성화합니다. 실제 PSP에서의 검증 전에는 Flash0 파일을 수정하지 마십시오.

## 모듈 구조

```text
include/                 공개 모듈 인터페이스
src/main.c               PRX 진입점, worker thread, 종료
src/plugin.c             플러그인 상태와 로그
src/browser_detect.c     브라우저 상태 감지 추상화
src/overlay.c            오버레이 수명주기
src/compositor.c         480×272 RGB565 합성 경계
src/input.c              PSP 버튼 입력 경계
src/chromium/             향후 Chromium 계층 연결 지점
config/chromium.ini      기본 런타임 설정
```

## 현재 제한

PSP의 기존 NetFront 내부 렌더러를 PRX 로드만으로 교체할 수는 없습니다. 브라우저 프로세스와 주소 표시줄·탐색 기능의 통합은 별도 조사 대상입니다. 현재 구현은 안전한 no-op 브라우저 감지와 클리어 가능한 오버레이 surface를 제공하며, 실제 브라우저 후킹이나 Chromium 코드 임베딩은 의도적으로 수행하지 않습니다.

## 개발 단계

1. PRX 빌드·로그·종료 안정성
2. 실제 ARK-5에서 VSH 로딩 확인
3. 브라우저 프로세스/화면 상태 분석
4. GU 프레임버퍼 오버레이 검증
5. 최소 HTML/CSS 렌더러 또는 Chromium 구성요소의 타당성 평가
6. 네트워크·일본어·메모리 스트레스 테스트

## 라이선스

프로젝트 코드의 라이선스는 추후 확정합니다. 외부 Chromium/PSPSDK 코드는 각 원본 라이선스를 유지하며, 이 저장소에는 현재 외부 Chromium 코드가 포함되어 있지 않습니다.
