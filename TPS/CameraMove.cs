using UnityEngine;

public class CameraMove : MonoBehaviour
{
    //--- 外部で使う変数
    [SerializeField]
    GameObject Player; //カメラが追いかける相手
    [SerializeField]
    float Distance = 5.0f; //プレイヤーとカメラの間の距離
    [SerializeField]
    float Height = 1.0f; //プレイヤーとカメラの間の高さ

    [SerializeField]
    float MouseSpeedX = 1.0f; //マウスの横方向の感度
    [SerializeField]
    float MouseSpeedY = 1.0f; //マウスの縦方向の感度

    // Start is called once before the first execution of Update after the MonoBehaviour is created
    void Start()
    {
        
    }

    // Update is called once per frame
    void Update()
    {
        //マウスの移動量を取得
        float mouseX = Input.GetAxis("Mouse X");
        float mouseY = Input.GetAxis("Mouse Y");
        //マウスの移動感度を適用
        mouseX *= MouseSpeedX;
        mouseY *= MouseSpeedY;

        //回転の中心となるプレイヤーの位置を取得
        Vector3 playerPos = Player.transform.position;
        //カメラの高さを変更
        playerPos.y += Height;


        //とある場所を中心に回転させる関数
        transform.RotateAround(
            playerPos,   //回転の中心位置
            Vector3.up,  //回転の軸
            mouseX       //回転量
            );

        //横回転したのち、カメラの横方向を軸に回転
        transform.RotateAround(
            playerPos,
            transform.right, //カメラの横方向
            mouseY
            );

        //プレイヤーとカメラの位置を一定の距離にする処理
        //相手（カメラ）と自分（プレイヤー）の位置で引き算すると
        //移動量が計算できる（位置ー位置＝移動量）
        Vector3 camPos = transform.position;
        Vector3 move = transform.forward * -1;

        //moveの移動量を１にする
        move.Normalize();

        //設定されている距離だけプレイヤーから離す
        playerPos += move * Distance;

        //離した場所をカメラの新しい場所とする
        transform.position = playerPos;
    }
}
