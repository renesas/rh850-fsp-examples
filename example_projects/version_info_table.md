# Version matrix for CC-RH Compiler

The following table contains the most recent FSP version usable with each example project
(e2studio / Renesas CC-RH), per RH850 U2x device family.
An example project is retained at the specified version due to build errors, or functional
errors observed during internal regression testing.

WARNING: Using a different version of FSP than the one specified below may result in build
errors or operational issues which may require further debugging.

|                                                                               | RH850U2Ax   | RH850U2Bx   | RH850U2Cx   |
|:------------------------------------------------------------------------------|:------------|:------------|:------------|
| rh850u2x/bsp                                                                  |             | 1.1.0       |             |
| rh850u2x/lwIP/lwip_ether_ep                                                   |             | 1.1.0       |             |
| rh850u2x/r_adcj/r_adcj_ep                                                     | 1.1.0       |             |             |
| rh850u2x/r_adck/r_adck_ep                                                     |             |             | 1.1.0       |
| rh850u2x/r_atu/r_atu_ep                                                       |             | 1.1.0       |             |
| rh850u2x/r_atu_timera/r_atu_timera_ep                                         |             | 1.1.0       |             |
| rh850u2x/r_atu_timerb/r_atu_timerb_ep                                         |             | 1.1.0       |             |
| rh850u2x/r_atu_timerc/r_atu_timerc_ep                                         |             | 1.1.0       |             |
| rh850u2x/r_atu_timerc_pwm/r_atu_timerc_pwm_ep                                 |             | 1.1.0       |             |
| rh850u2x/r_atu_timerd/r_atu_timerd_ep                                         |             | 1.1.0       |             |
| rh850u2x/r_atu_timere/r_atu_timere_ep                                         |             | 1.1.0       |             |
| rh850u2x/r_atu_timerf/r_atu_timerf_ep                                         |             | 1.1.0       |             |
| rh850u2x/r_atu_timerg/r_atu_timerg_ep                                         |             | 1.1.0       |             |
| rh850u2x/r_cadc/r_cadc_ep                                                     |             | 1.1.0       |             |
| rh850u2x/r_canfd/canfd_loopback_u2a16_ep                                      | 1.1.0       |             |             |
| rh850u2x/r_canfd/canfd_loopback_u2b10_ep                                      |             | 1.1.0       |             |
| rh850u2x/r_canfd/canfd_loopback_u2b6_ep                                       |             | 1.1.0       |             |
| rh850u2x/r_canfd/canfd_loopback_u2c8_ep                                       |             |             | 1.1.0       |
| rh850u2x/r_canxl/canxl_loopback_u2c8_ep                                       |             |             | 1.1.0       |
| rh850u2x/r_cgc/r_cgc_ep                                                       |             | 1.1.0       |             |
| rh850u2x/r_clma                                                               |             | 1.1.0       |             |
| rh850u2x/r_crc/crc_ep                                                         |             | 1.1.0       |             |
| rh850u2x/r_cxpi/cxpi_ep                                                       | 1.1.0       |             |             |
| rh850u2x/r_dfe/r_dfe_ep                                                       |             | 1.1.0       |             |
| rh850u2x/r_dmac/dmac_ep                                                       |             | 1.1.0       |             |
| rh850u2x/r_dsadc/r_dsadc_ep                                                   |             | 1.1.0       |             |
| rh850u2x/r_dsmif/r_dsmif_ep                                                   |             | 1.1.0       |             |
| rh850u2x/r_dtsc/dtsc_ep                                                       |             | 1.1.0       |             |
| rh850u2x/r_ecm/ecm_ep                                                         |             | 1.1.0       |             |
| rh850u2x/r_eint_swint/eint_swint_ep                                           | 1.1.0       |             |             |
| rh850u2x/r_emu3s/emu3s_u2b6_ep                                                |             | 1.1.0       |             |
| rh850u2x/r_enca/enca_u2cx_ep                                                  |             |             | 1.1.0       |
| rh850u2x/r_ether_avb/r_ether_avb_ep                                           | 1.1.0       |             |             |
| rh850u2x/r_ether_t1s/ether_t1s_loopback_ep_u2c8                               |             |             | 1.1.0       |
| rh850u2x/r_ether_tsn/r_ether_tsn_ep                                           |             | 1.1.0       |             |
| rh850u2x/r_ether_tsn/r_ether_tsn_u2c8_etnd1_ep                                |             |             | 1.1.0       |
| rh850u2x/r_fcmp/r_fcmp_ep                                                     |             | 1.1.0       |             |
| rh850u2x/r_flash/flash_ep                                                     |             |             | 1.1.0       |
| rh850u2x/r_fr/r_fr_ep_u2ax                                                    | 1.1.0       |             |             |
| rh850u2x/r_gtm/r_gtm_ep                                                       |             | 1.1.0       |             |
| rh850u2x/r_gtm_atom/r_gtm_atom_ep                                             |             | 1.1.0       |             |
| rh850u2x/r_gtm_axim/r_gtm_axim_ep                                             |             | 1.1.0       |             |
| rh850u2x/r_gtm_dpll/r_gtm_dpll_ep                                             |             | 1.1.0       |             |
| rh850u2x/r_gtm_dtm/r_gtm_dtm_ep                                               |             | 1.1.0       |             |
| rh850u2x/r_gtm_mcs/r_gtm_mcs_adci_u2b6_ep                                     |             | 1.1.0       |             |
| rh850u2x/r_gtm_mcs/r_gtm_mcs_mutex_u2a16_ep                                   | 1.1.0       |             |             |
| rh850u2x/r_gtm_psm/r_gtm_psm_ep                                               |             | 1.1.0       |             |
| rh850u2x/r_gtm_spe/r_gtm_spe_ep                                               |             | 1.1.0       |             |
| rh850u2x/r_gtm_tim/r_gtm_tim_ep                                               |             | 1.1.0       |             |
| rh850u2x/r_gtm_tio/r_gtm_tio_ep                                               |             | 1.1.0       |             |
| rh850u2x/r_gtm_tom/r_gtm_tom_ep                                               |             | 1.1.0       |             |
| rh850u2x/r_hrpwm/r_hrpwm_ep                                                   |             | 1.1.0       |             |
| rh850u2x/r_i3c/i3c_ep                                                         |             |             | 1.1.0       |
| rh850u2x/r_icu/icu_ep                                                         |             | 1.1.0       |             |
| rh850u2x/r_iic_b_master/iic_b_master_ep                                       |             |             | 1.1.0       |
| rh850u2x/r_iic_b_slave/iic_b_slave_ep                                         |             |             | 1.1.0       |
| rh850u2x/r_iic_master/iic_master_ep                                           |             | 1.1.0       |             |
| rh850u2x/r_iic_slave/iic_slave_ep                                             |             | 1.1.0       |             |
| rh850u2x/r_ioport/r_ioport_ep                                                 |             | 1.1.0       |             |
| rh850u2x/r_ipi                                                                |             | 1.1.0       |             |
| rh850u2x/r_lps/r_lps_ep                                                       | 1.1.0       |             |             |
| rh850u2x/r_ltsc/ltsc_ep                                                       |             | 1.1.0       |             |
| rh850u2x/r_mmca/mmca_ep                                                       |             |             | 1.1.0       |
| rh850u2x/r_mspi/mspi_ep                                                       |             | 1.1.0       |             |
| rh850u2x/r_ostm/r_ostm_ep                                                     |             | 1.1.0       |             |
| rh850u2x/r_ots/ots_ep                                                         |             | 1.1.0       |             |
| rh850u2x/r_pic/r_pic_ep                                                       | 1.1.0       |             |             |
| rh850u2x/r_psi5/psi5_ep                                                       |             | 1.1.0       |             |
| rh850u2x/r_psi5s/psi5s_ep                                                     |             | 1.1.0       |             |
| rh850u2x/r_psi5s_uart/psi5s_uart_ep                                           |             | 1.1.0       |             |
| rh850u2x/r_pwm_diag/pwm_diag_ep                                               |             |             | 1.1.0       |
| rh850u2x/r_rdc3al/rdc3al_u2x_ep                                               |             | 1.1.0       |             |
| rh850u2x/r_rdc3as/r_rdc3as_ep                                                 |             | 1.1.0       |             |
| rh850u2x/r_rhsb/rhsb_msc_ep                                                   |             | 1.1.0       |             |
| rh850u2x/r_rhsif/rhsif_ep                                                     | 1.1.0       |             |             |
| rh850u2x/r_rlin3_lin/r_rlin3_lin_ep                                           | 1.1.0       |             |             |
| rh850u2x/r_rlin3_uart/rlin3_uart_ep                                           | 1.1.0       |             |             |
| rh850u2x/r_rsent_sent/rsent_sent_ep                                           | 1.1.0       |             |             |
| rh850u2x/r_rtca/rtca_ep                                                       | 1.1.0       |             |             |
| rh850u2x/r_sci3_spi/sci3_spi_ep                                               | 1.1.0       |             |             |
| rh850u2x/r_sci3_uart/sci3_uart_ep                                             | 1.1.0       |             |             |
| rh850u2x/r_sfma/sfma_ep                                                       |             | 1.1.0       |             |
| rh850u2x/r_ssi                                                                |             |             | 1.1.0       |
| rh850u2x/r_tapa/tapa_hiz_ep                                                   |             | 1.1.0       |             |
| rh850u2x/r_taud/taud_ep                                                       |             |             | 1.1.0       |
| rh850u2x/r_taud_three_phase/taud_three_phase_ep                               | 1.1.0       |             |             |
| rh850u2x/r_tauj/tauj_ep                                                       |             |             | 1.1.0       |
| rh850u2x/r_tpba/r_tpba_ep                                                     |             | 1.1.0       |             |
| rh850u2x/r_tptm/r_tptm_ep                                                     | 1.1.0       |             |             |
| rh850u2x/r_tsg3/tsg3_ep                                                       |             | 1.1.0       |             |
| rh850u2x/r_vmon/vmon_ep                                                       |             | 1.1.0       |             |
| rh850u2x/r_wdt/wdt_ep                                                         |             | 1.1.0       |             |
| rh850u2x/rm_audio/audio_play_basic_ep                                         |             |             | 1.1.0       |
| rh850u2x/rm_audio/audio_record_basic_ep                                       |             |             | 1.1.0       |
| rh850u2x/rm_block_media_mmc/block_media_mmc_ep                                |             |             | 1.1.0       |
| rh850u2x/rm_block_media_spi/block_media_spi_ep                                |             |             | 1.1.0       |
| rh850u2x/rm_bmic/bmic_ep                                                      | 1.1.0       |             |             |
| rh850u2x/rm_can_eth_routing/can_eth_routing_u2c8_ep                           |             |             | 1.1.0       |
| rh850u2x/rm_can_transport/can_transport_ep                                    |             |             | 1.1.0       |
| rh850u2x/rm_canfd_hw_routing/rm_canfd_hw_routing_loopback_ep                  | 1.1.0       |             |             |
| rh850u2x/rm_fatfs_block_media/fatfs_block_media_ep                            |             |             | 1.1.0       |
| rh850u2x/rm_freertos_port/freertos_timeslicing_ep                             | 1.1.0       |             |             |
| rh850u2x/rm_lin_stack/rm_lin_stack_loopback_ep                                |             |             | 1.1.0       |
| rh850u2x/rm_littlefs_spi_flash/littlefs_spi_flash_ep                          | 1.1.0       |             |             |
| rh850u2x/rm_motor_120_degree/motor_control_120_hall_ep                        |             | 1.1.0       |             |
| rh850u2x/rm_motor_120_degree/motor_control_120_sensorless_ep                  |             | 1.1.0       |             |
| rh850u2x/rm_motor_180_degree/motor_180_control_hall_ep                        |             | 1.1.0       |             |
| rh850u2x/rm_motor_180_degree/motor_180_control_sensorless_ep                  |             | 1.1.0       |             |
| rh850u2x/rm_motor_dual/motor_control_dual_sensorless_sensorless_ep            |             | 1.1.0       |             |
| rh850u2x/rm_motor_encoder/motor_control_vector_encoder_with_emu3s_ep          |             | 1.1.0       |             |
| rh850u2x/rm_motor_encoder/motor_control_vector_encoder_without_emu3s_ep       |             | 1.1.0       |             |
| rh850u2x/rm_motor_hall/motor_control_vector_hall_ep                           |             | 1.1.0       |             |
| rh850u2x/rm_motor_resolver/motor_control_vector_resolver_with_emu3s_ep        |             | 1.1.0       |             |
| rh850u2x/rm_motor_resolver/motor_control_vector_resolver_without_emu3s_ep     |             | 1.1.0       |             |
| rh850u2x/rm_motor_sensorless/motor_control_vector_sensorless_with_emu3s_ep    |             | 1.1.0       |             |
| rh850u2x/rm_motor_sensorless/motor_control_vector_sensorless_without_emu3s_ep |             | 1.1.0       |             |
| rh850u2x/rm_pmic_raa271081/pmic_raa271081_ep                                  |             |             | 1.1.0       |
| rh850u2x/rm_pmic_raa271082/pmic_raa271082_ep                                  |             | 1.1.0       |             |
| rh850u2x/rm_pmic_raa271084/pmic_raa271084_ep                                  |             | 1.1.0       |             |
| rh850u2x/rm_position_sensor/position_sensor_ep                                | 1.1.0       |             |             |
| rh850u2x/rm_rgbic/rgbic_ep                                                    |             | 1.1.0       |             |
| rh850u2x/rm_stepper_motor_open_loop/stepper_motor_open_loop_ep                |             | 1.1.0       |             |
| rh850u2x/rm_stepper_motor_resolver/stepper_motor_control_vector_resolver_ep   |             | 1.1.0       |             |
| y-rh850-u2b10-tb-raa271084/rm_pmic/rm_pmic_raa271084/pmic_raa271084_ep        |             | 1.1.0       |             |

