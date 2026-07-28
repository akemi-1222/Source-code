using UnityEngine;

public class PlayerMove : MonoBehaviour
{
    public Transform Camera;
    public float PlayerSpeed;
    public float RotationSpeed;
    public float JumpPower = 5.0f;

    public bool isGround;

    Rigidbody rb;

    Vector3 speed = Vector3.zero;
    Vector3 rot = Vector3.zero;

    public Animator PlayerAnimator;
    bool isRun;

    void Start()
    {
        rb = GetComponent<Rigidbody>();
    }

    void Update()
    {
        Move();
        Rotation();
        Jump();

        Camera.transform.position = transform.position;
    }

    void Move()
    {
        speed = Vector3.zero;
        rot.y = 0;
        isRun = false;

        if (Input.GetKey(KeyCode.W))
        {
            rot.y = 0;
            MoveSet();
        }
        if (Input.GetKey(KeyCode.S))
        {
            rot.y = 180;
            MoveSet();
        }
        if (Input.GetKey(KeyCode.A))
        {
            rot.y = -90;
            MoveSet();
        }
        if (Input.GetKey(KeyCode.D))
        {
            rot.y = 90;
            MoveSet();
        }

        transform.Translate(speed * Time.deltaTime);
        PlayerAnimator.SetBool("run", isRun);
        //PlayerAnimator.SetBool("run", false);
    }

    void MoveSet()
    {
        speed.z = PlayerSpeed;
        transform.eulerAngles = Camera.transform.eulerAngles + rot;
        isRun = true;
        //PlayerAnimator.SetBool("run", true);
    }

    void Rotation()
    {
        var speed = Vector3.zero;
        if (Input.GetKey(KeyCode.LeftArrow))
        {
            speed.y = -RotationSpeed;
        }
        if (Input.GetKey(KeyCode.RightArrow))
        {
            speed.y = RotationSpeed;
        }

        Camera.transform.eulerAngles += speed * Time.deltaTime;
    }

    void Jump()
    {
        PlayerAnimator.SetBool("jump", false);

        if (Input.GetKeyDown(KeyCode.Space) && isGround)
        {
            rb.AddForce(Vector3.up * JumpPower, ForceMode.Impulse);
            isGround = false;
            //PlayerAnimator.SetTrigger("jump");
            PlayerAnimator.SetBool("jump", true);
        }
    }

    void OnCollisionEnter(Collision collision)
    {
        if (collision.gameObject.CompareTag("Ground"))
        {
            isGround = true;
        }
    }

    //// ---------- Inspectorで設定 ----------
    //[SerializeField]
    //float speed = 5.0f;      // 移動速度

    //[SerializeField]
    //Transform cam;           // カメラのTransform

    //Rigidbody rb;

    //void Start()
    //{
    //    // Rigidbodyを取得
    //    rb = GetComponent<Rigidbody>();

    //    // 回転しないように固定（転倒防止）
    //    rb.freezeRotation = true;
    //}

    //// FixedUpdateは物理処理用
    //void FixedUpdate()
    //{
    //    // -----------------------
    //    // 入力取得
    //    // -----------------------
    //    float h = Input.GetAxis("Horizontal");
    //    float v = Input.GetAxis("Vertical");

    //    // -----------------------
    //    // カメラ基準の移動方向
    //    // -----------------------
    //    Vector3 move = cam.forward * v + cam.right * h;

    //    // 上下移動を無効化
    //    move.y = 0f;

    //    // 移動方向を正規化
    //    move.Normalize();

    //    // -----------------------
    //    // 現在の速度を取得
    //    // -----------------------
    //    Vector3 currentVelocity = rb.linearVelocity;

    //    // 新しい速度（Y方向はそのまま）
    //    Vector3 targetVelocity = new Vector3(
    //        move.x * speed,
    //        currentVelocity.y,
    //        move.z * speed
    //    );

    //    // 速度を直接設定
    //    rb.linearVelocity = targetVelocity;
    //}

}
